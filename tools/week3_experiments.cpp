// week3_experiments.cpp
// Week 3 runner: the Week 2 suite (E01-E08, Standard and Mixed, five seeds, even vs
// prime m, timing) on REAL data: an English word list read from a file and split
// into 50,000 members and 50,000 non-members with a fixed seed.
// Usage: bloom_week3 [word list] [output folder]
//        (defaults: data/real/words_alpha.txt and results/week3)
// Exit codes: 0 all checks passed, 1 a check failed, 2 bad input (file, folder, too few words), 3 other error.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>
#include "BloomFilter.h"
#include "DataGenerator.h"
#include "Experiment.h"
#include "ExperimentStats.h"
#include "HashFunctions.h"
#include "RealDataset.h"

using namespace bloom;

namespace {

const std::size_t MEMBERS = 50000;
const std::size_t NONMEMBERS = 50000;
const std::vector<std::uint64_t> SEEDS = {42, 1001, 2026, 31337, 777777};
const std::size_t SUITE_REPEATS = 3;     // Timing repeats per suite run (median)
const std::size_t BENCHMARK_REPEATS = 9; // Timing repeats for the benchmark file
const std::size_t COMPARISON_K = 7;
const std::size_t COMPARISON_EVEN_M = 500000;

std::size_t Failedchecks = 0;

void Checkthat(bool Condition, const std::string& What, std::ostream& Log) {
    if (!Condition) {
        ++Failedchecks;
        Log << "CHECK FAILED: " << What << "\n";
    }
}

std::string Fixed(double Value, int Decimals) {
    std::ostringstream Out;
    Out << std::fixed << std::setprecision(Decimals) << Value;
    return Out.str();
}

std::string Percent(double Ratio, int Decimals) {
    return Fixed(Ratio * 100.0, Decimals) + "%";
}

std::string Hex(std::uint64_t Value) {
    std::ostringstream Out;
    Out << "0x" << std::hex << std::setw(16) << std::setfill('0') << Value;
    return Out.str();
}

std::string Environmenttext() {
    std::string Text = "Compiler: ";
#if defined(__clang__)
    Text += "clang " __clang_version__;
#elif defined(__GNUC__)
    Text += "g++ " __VERSION__;
#elif defined(_MSC_VER)
    Text += "MSVC " + std::to_string(_MSC_VER);
#else
    Text += "unknown";
#endif
#if defined(_WIN32)
    Text += ", OS: Windows";
#elif defined(__linux__)
    Text += ", OS: Linux";
#else
    Text += ", OS: other";
#endif
#if defined(NDEBUG)
    Text += ", build: release (NDEBUG)";
#else
    Text += ", build: no NDEBUG (timings may be slower)";
#endif
    return Text;
}

std::size_t Nextprime(std::size_t Value) {
    while (!Isprime(Value)) {
        ++Value;
    }
    return Value;
}

// Parity model for the Standard hash with even m (docs/Hash_Quality_Review.md, section 5).
double Paritymodelfpr(std::size_t m, std::size_t k, std::size_t n) {
    const double Half = static_cast<double>(k / 2);
    const double Up = static_cast<double>((k + 1) / 2);
    const double Loadeven = static_cast<double>(n) * (static_cast<double>(k) + Half) / static_cast<double>(m);
    const double Loadodd = static_cast<double>(n) * Up / static_cast<double>(m);
    const double Peven = 1.0 - std::exp(-Loadeven);
    const double Podd = 1.0 - std::exp(-Loadodd);
    return 0.5 * std::pow(Peven, static_cast<double>(k)) + 0.5 * std::pow(Podd, Up) * std::pow(Peven, Half);
}

bool Writefile(const std::string& Path, const std::string& Text) {
    std::ofstream Out(Path, std::ios::binary);
    Out << Text;
    return static_cast<bool>(Out);
}

void Checkresult(const ExperimentResult& R, std::ostream& Log) {
    const std::string Name = R.Config.Id + " " + Getstrategyname(R.Config.Strategy) + " seed " +
                             std::to_string(R.Seed);
    Checkthat(R.Falsenegative == 0, Name + ": FN = 0", Log);
    Checkthat(R.Truepositive + R.Falsenegative == R.Membercount, Name + ": TP + FN = members", Log);
    Checkthat(R.Truenegative + R.Falsepositive == R.Nonmembercount, Name + ": TN + FP = non-members", Log);
    Checkthat(R.Truepositive + R.Truenegative + R.Falsepositive + R.Falsenegative ==
                  R.Membercount + R.Nonmembercount, Name + ": total queries", Log);
    Checkthat(R.Setbits <= R.Config.m, Name + ": set bits <= m", Log);
    Checkthat(R.Actualprobes <= R.Maxprobes, Name + ": actual probes <= max probes", Log);
    Checkthat(R.Memberprobes == R.Membercount * R.Config.k, Name + ": every member checks k bits", Log);
    Checkthat(R.Storagebytes >= R.Theorybytes, Name + ": storage >= m / 8 bytes", Log);
}

// Reads the CSV back and checks the row count and the FP column against the results.
void Checkcsv(const std::string& Path, const std::vector<ExperimentResult>& Results, std::ostream& Log) {
    std::ifstream In(Path);
    std::string Line;
    std::getline(In, Line);
    Checkthat(Line == Resultcsvheader(), "CSV header", Log);
    std::size_t Row = 0;
    while (std::getline(In, Line)) {
        if (Row < Results.size()) {
            Checkthat(Line == Resultcsvrow(Results[Row]), "CSV row " + std::to_string(Row + 1) + " matches", Log);
        }
        ++Row;
    }
    Checkthat(Row == Results.size(), "CSV row count " + std::to_string(Row), Log);
}

}

int Runweek3(const std::string& Wordfile, const std::string& Folder) {
    std::ostringstream Log;
    std::cout << "BLOOM FILTER - WEEK 3 EXPERIMENTS (REAL DATA)\n" << Environmenttext() << "\n"
              << "Word list: " << Wordfile << "\nOutput folder: " << Folder << "\n\n";
    WordlistStats Stats;
    std::vector<std::string> Words;
    try {
        Words = Loadwordlist(Wordfile, Stats);
    } catch (const std::exception& Error) {
        std::cout << "ERROR: " << Error.what() << "\n"
                  << "(the word list is not stored in the repository; download it with python tools/get_real_dataset.py)\n";
        return 2;
    }
    if (Words.size() < MEMBERS + NONMEMBERS) { // checked here so a small file ends with a message, not a crash
        std::cout << "ERROR: the word list has " << Words.size() << " distinct valid words, but " << MEMBERS
                  << " members + " << NONMEMBERS << " non-members need " << MEMBERS + NONMEMBERS << ".\n";
        return 2;
    }
    std::error_code Foldererror;
    std::filesystem::create_directories(Folder, Foldererror);
    if (Foldererror || !std::filesystem::is_directory(Folder)) {
        std::cout << "ERROR: cannot use output folder " << Folder << "\n";
        return 2;
    }
    Dataset Allwords;
    Allwords.Members = Words;
    // 1. Datasets: one per seed, shared by every setting so the comparison is fair.
    std::map<std::uint64_t, Dataset> Datasets;
    std::ostringstream Validation;
    Validation << "WEEK 3 DATASET VALIDATION (REAL DATA)\n" << Environmenttext() << "\n"
               << "Word list file: " << Wordfile << "\n"
               << "  Lines read            : " << Stats.Linesread << "\n"
               << "  Empty lines           : " << Stats.Emptylines << "\n"
               << "  Invalid lines         : " << Stats.Invalidlines << " (not 1..64 letters a-z after cleaning)\n"
               << "  Duplicate lines       : " << Stats.Duplicatelines << "\n"
               << "  Lines ending with CR  : " << Stats.Crlines << " (Windows line ends, removed)\n"
               << "  Changed by trim/lower : " << Stats.Normalizedlines << "\n"
               << "  Distinct words kept   : " << Stats.Keptwords << "\n"
               << "  Digest of kept words  : " << Hex(Datasetdigest(Allwords)) << "\n"
               << "Split: Splitwords(words, " << MEMBERS << ", " << NONMEMBERS
               << ", seed), Fisher-Yates with mt19937_64 and plain %.\n"
               << "Words not used in a split stay outside both lists.\n\n";
    Checkthat(Stats.Keptwords >= MEMBERS + NONMEMBERS, "enough distinct words", Log);
    Checkthat(Stats.Linesread == Stats.Emptylines + Stats.Invalidlines + Stats.Duplicatelines + Stats.Keptwords,
              "line counts add up", Log);
    for (std::uint64_t Seed : SEEDS) {
        Dataset Data = Splitwords(Words, MEMBERS, NONMEMBERS, Seed);
        const bool Valid = DataGenerator::Isvaliddataset(Data);
        Checkthat(Data.Members.size() == MEMBERS, "seed " + std::to_string(Seed) + ": member count", Log);
        Checkthat(Data.Nonmembers.size() == NONMEMBERS, "seed " + std::to_string(Seed) + ": non-member count", Log);
        Checkthat(Valid, "seed " + std::to_string(Seed) + ": distinct and disjoint", Log);
        const Dataset Again = Splitwords(Words, MEMBERS, NONMEMBERS, Seed);
        Checkthat(Datasetdigest(Again) == Datasetdigest(Data), "seed " + std::to_string(Seed) + ": reproducible", Log);
        Validation << "Seed " << Seed << "\n"
                   << "  Members        : " << Data.Members.size() << "\n"
                   << "  Non-members    : " << Data.Nonmembers.size() << "\n"
                   << "  Distinct and disjoint : " << (Valid ? "yes" : "NO") << "\n"
                   << "  Same split when made again : "
                   << (Datasetdigest(Again) == Datasetdigest(Data) ? "yes" : "NO") << "\n"
                   << "  Digest (FNV-1a of all words) : " << Hex(Datasetdigest(Data)) << "\n"
                   << "  First members  : " << Data.Members[0] << ", " << Data.Members[1] << ", "
                   << Data.Members[2] << "\n"
                   << "  First non-members : " << Data.Nonmembers[0] << ", " << Data.Nonmembers[1] << ", "
                   << Data.Nonmembers[2] << "\n\n";
        Datasets.emplace(Seed, std::move(Data));
    }
    Validation << "The digests let another computer check that it used the same words and split.\n";
    // 2. Main suite: E01-E08 for both hash strategies and all seeds.
    std::vector<ExperimentResult> Suite;
    for (HashStrategy Strategy : {HashStrategy::STANDARD, HashStrategy::MIXED}) {
        for (const ExperimentConfig& Config : Week2suite(Strategy)) {
            for (std::uint64_t Seed : SEEDS) {
                Suite.push_back(Runexperiment(Config, Datasets.at(Seed), Seed, SUITE_REPEATS));
                Checkresult(Suite.back(), Log);
            }
        }
    }
    std::ostringstream Csv;
    Csv << Resultcsvheader() << "\n";
    for (const ExperimentResult& R : Suite) {
        Csv << Resultcsvrow(R) << "\n";
    }
    const std::string Suitepath = Folder + "/week3_experiment_results.csv";
    Checkthat(Writefile(Suitepath, Csv.str()), "write " + Suitepath, Log);
    Checkcsv(Suitepath, Suite, Log);
    // 3. Hash comparison: k = 7, even m vs the next prime, Standard vs Mixed.
    const std::size_t Primem = Nextprime(COMPARISON_EVEN_M);
    std::ostringstream Comparison;
    Comparison << "label,seed,strategy,m,m_is_prime,k,n,fp,tn,fpr,fpr_ci_low,fpr_ci_high,theory_fpr,gap_points,"
                  "parity_model_fpr,set_bits,fill_ratio,expected_fill,even_hit_share,expected_even_share,"
                  "all_even_items,repeated_positions\n";
    for (std::size_t m : {COMPARISON_EVEN_M, Primem}) {
        for (HashStrategy Strategy : {HashStrategy::STANDARD, HashStrategy::MIXED}) {
            const std::string Label = Getstrategyname(Strategy) + (m % 2 == 0 ? " even m" : " prime m");
            for (std::uint64_t Seed : SEEDS) {
                const Dataset& Data = Datasets.at(Seed);
                const ExperimentConfig Config{"H", m, COMPARISON_K, Strategy};
                const ExperimentResult R = Runexperiment(Config, Data, Seed, 1);
                Checkresult(R, Log);
                BloomFilter Filter(m, COMPARISON_K, Strategy);
                const PositionStats P = Analyzepositions(Filter, Data.Members);
                const bool Modelapplies = Strategy == HashStrategy::STANDARD && m % 2 == 0;
                Comparison << Label << "," << Seed << "," << Getstrategyname(Strategy) << "," << m << ","
                           << (Isprime(m) ? "yes" : "no") << "," << COMPARISON_K << "," << R.Membercount << ","
                           << R.Falsepositive << "," << R.Truenegative << "," << Fixed(R.Fpr, 6) << ","
                           << Fixed(R.Fprci.Low, 6) << "," << Fixed(R.Fprci.High, 6) << ","
                           << Fixed(R.Theoryfpr, 6) << "," << Fixed(R.Fprgap * 100.0, 4) << ","
                           << (Modelapplies ? Fixed(Paritymodelfpr(m, COMPARISON_K, R.Membercount), 6) : "")
                           << "," << R.Setbits << "," << Fixed(R.Fillratio, 6) << "," << Fixed(R.Expectedfill, 6)
                           << "," << Fixed(static_cast<double>(P.Evenhits) / static_cast<double>(P.Totalhits), 6)
                           << "," << Fixed(P.Expectedevenshare, 6) << "," << P.Allevenitems << ","
                           << P.Repeatedpositions << "\n";
            }
        }
    }
    Checkthat(Isprime(Primem) && !Isprime(COMPARISON_EVEN_M), "prime check of m", Log);
    Checkthat(Writefile(Folder + "/week3_hash_comparison.csv", Comparison.str()), "write hash comparison", Log);
    // 4. Benchmark: seed 42, more timing repeats, median times.
    std::ostringstream Bench;
    Bench << "id,strategy,m,k,n,queries,repeats,insert_ms,query_ms,total_ms,ns_per_insert,ns_per_query,"
             "theory_bytes,storage_bytes,filter_object_bytes,saved_ratio\n";
    const Dataset& Benchdata = Datasets.at(SEEDS.front());
    for (HashStrategy Strategy : {HashStrategy::STANDARD, HashStrategy::MIXED}) {
        for (const ExperimentConfig& Config : Week2suite(Strategy)) {
            const ExperimentResult R = Runexperiment(Config, Benchdata, SEEDS.front(), BENCHMARK_REPEATS);
            const double Queries = static_cast<double>(R.Membercount + R.Nonmembercount);
            Bench << Config.Id << "," << Getstrategyname(Strategy) << "," << Config.m << "," << Config.k << ","
                  << R.Membercount << "," << R.Membercount + R.Nonmembercount << "," << BENCHMARK_REPEATS << ","
                  << Fixed(R.Insertms, 3) << "," << Fixed(R.Queryms, 3) << "," << Fixed(R.Totalms, 3) << ","
                  << Fixed(R.Insertms * 1e6 / static_cast<double>(R.Membercount), 1) << ","
                  << Fixed(R.Queryms * 1e6 / Queries, 1) << "," << R.Theorybytes << "," << R.Storagebytes << ","
                  << sizeof(BloomFilter) << "," << Fixed(R.Savedratio, 6) << "\n";
        }
    }
    Checkthat(Writefile(Folder + "/week3_benchmark_results.csv", Bench.str()), "write benchmark", Log);
    // 5. Readable summary: mean over the five seeds and pooled FP with a 95% interval.
    std::ostringstream Text;
    Text << "WEEK 3 EXPERIMENT RESULTS (REAL DATA: " << Wordfile << ")\n" << Environmenttext() << "\n"
         << "Each run: insert " << MEMBERS << " members, query all " << MEMBERS << " members and " << NONMEMBERS
         << " non-members (" << MEMBERS + NONMEMBERS << " queries).\n"
         << "Seeds: ";
    for (std::size_t i = 0; i < SEEDS.size(); ++i) {
        Text << (i > 0 ? ", " : "") << SEEDS[i];
    }
    Text << ". Raw rows: week3_experiment_results.csv (" << Suite.size() << " runs).\n"
         << "Theory: FPR ~= (1 - e^(-kn/m))^k. Gap = measured - theory in percentage points.\n"
         << "Pooled: FP and TN added over the five seeds (250,000 non-member queries).\n\n";
    for (HashStrategy Strategy : {HashStrategy::STANDARD, HashStrategy::MIXED}) {
        Text << "Hash strategy: " << Getstrategyname(Strategy) << "\n";
        for (const ExperimentConfig& Config : Week2suite(Strategy)) {
            std::size_t Fp = 0;
            std::size_t Tn = 0;
            std::size_t Fn = 0;
            double Minfpr = 1.0;
            double Maxfpr = 0.0;
            double Fill = 0.0;
            double Saved = 0.0;
            double Theory = 0.0;
            double Expectedfill = 0.0;
            double Optimalk = 0.0;
            for (const ExperimentResult& R : Suite) {
                if (R.Config.Id != Config.Id || R.Config.Strategy != Strategy) {
                    continue;
                }
                Fp += R.Falsepositive;
                Tn += R.Truenegative;
                Fn += R.Falsenegative;
                Minfpr = std::min(Minfpr, R.Fpr);
                Maxfpr = std::max(Maxfpr, R.Fpr);
                Fill += R.Fillratio / static_cast<double>(SEEDS.size());
                Saved += R.Savedratio / static_cast<double>(SEEDS.size());
                Theory = R.Theoryfpr;
                Expectedfill = R.Expectedfill;
                Optimalk = R.Optimalk;
            }
            const double Pooled = static_cast<double>(Fp) / static_cast<double>(Fp + Tn);
            const Interval Ci = Wilsoninterval(Fp, Fp + Tn);
            Text << "  " << Config.Id << "  m=" << Config.m << " k=" << Config.k << " (k_opt=" << Fixed(Optimalk, 2)
                 << ")\n"
                 << "      FPR pooled " << Percent(Pooled, 3) << "  95% CI [" << Percent(Ci.Low, 3) << ", "
                 << Percent(Ci.High, 3) << "]  per-seed range " << Percent(Minfpr, 3) << " to "
                 << Percent(Maxfpr, 3) << "\n"
                 << "      Theory " << Percent(Theory, 3) << "  gap " << Fixed((Pooled - Theory) * 100.0, 3)
                 << " points  ratio " << Fixed(Pooled / Theory, 3) << "\n";
            if (Strategy == HashStrategy::STANDARD && Config.m % 2 == 0) {
                Text << "      Parity model (Standard, even m) " << Percent(Paritymodelfpr(Config.m, Config.k, MEMBERS), 3)
                     << "\n";
            }
            Text << "      Fill " << Percent(Fill, 2) << " (expected " << Percent(Expectedfill, 2) << ")  FN total "
                 << Fn << "  probes saved by early exit " << Percent(Saved, 2) << "\n";
        }
        Text << "\n";
    }
    Text << "Hash comparison (k = 7, n = 50,000): week3_hash_comparison.csv. Prime m used: " << Primem << ".\n"
         << "Timing (seed 42, median of " << BENCHMARK_REPEATS << " runs): week3_benchmark_results.csv.\n"
         << "Timings depend on the computer and its load; compare them only within one run.\n\n";
    Text << "Consistency checks: " << (Failedchecks == 0 ? "all passed" : std::to_string(Failedchecks) + " FAILED")
         << "\n" << Log.str();
    Checkthat(Writefile(Folder + "/week3_dataset_validation.txt", Validation.str()), "write validation", Log);
    Checkthat(Writefile(Folder + "/week3_experiment_results.txt", Text.str()), "write summary", Log);
    std::cout << Text.str();
    if (Failedchecks != 0) {
        std::cout << "\nFAILED CHECKS: " << Failedchecks << "\n" << Log.str();
        return 1;
    }
    return 0;
}

int main(int Argc, char* Argv[]) {
    const std::string Wordfile = Argc > 1 ? Argv[1] : "data/real/words_alpha.txt";
    const std::string Folder = Argc > 2 ? Argv[2] : "results/week3";
    try {
        return Runweek3(Wordfile, Folder);
    } catch (const std::exception& Error) {
        std::cout << "ERROR: " << Error.what() << "\n";
        return 3;
    }
}
