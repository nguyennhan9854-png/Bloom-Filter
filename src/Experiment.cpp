// Experiment.cpp

#include "Experiment.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include "ExperimentStats.h"

namespace bloom {

namespace {

using Clock = std::chrono::steady_clock;

double Elapsedms(Clock::time_point Begin, Clock::time_point End) {
    return std::chrono::duration<double, std::milli>(End - Begin).count();
}

double Median(std::vector<double> Values) {
    std::sort(Values.begin(), Values.end());
    const std::size_t Middle = Values.size() / 2;
    if (Values.size() % 2 == 1) {
        return Values[Middle];
    }
    return (Values[Middle - 1] + Values[Middle]) / 2.0;
}

std::string Fixed(double Value, int Decimals) {
    std::ostringstream Out;
    Out << std::fixed << std::setprecision(Decimals) << Value;
    return Out.str();
}

}

std::vector<ExperimentConfig> Week2suite(HashStrategy Strategy) {
    return {
        {"E01", 250000, 3, Strategy},  // E01-E04: m grows, k = 3
        {"E02", 500000, 3, Strategy},
        {"E03", 750000, 3, Strategy},
        {"E04", 1000000, 3, Strategy},
        {"E05", 500000, 1, Strategy},  // E05-E08 with E02: k changes, m = 500,000
        {"E06", 500000, 5, Strategy},
        {"E07", 500000, 7, Strategy},  // Near k_opt = 6.93 for m / n = 10
        {"E08", 500000, 10, Strategy}
    };
}

// Time: O(total word length + (n + q) * k) per repeat, q = number of queries.
ExperimentResult Runexperiment(const ExperimentConfig& Config, const Dataset& Data,
                               std::uint64_t Seed, std::size_t Timingrepeats) {
    if (Data.Members.empty() || Data.Nonmembers.empty()) {
        throw std::invalid_argument("The experiment needs at least one member and one non-member.");
    }
    if (Timingrepeats == 0) {
        throw std::invalid_argument("Timingrepeats must be at least 1.");
    }
    ExperimentResult Result;
    Result.Config = Config;
    Result.Seed = Seed;
    Result.Membercount = Data.Members.size();
    Result.Nonmembercount = Data.Nonmembers.size();
    std::vector<double> Inserttimes;
    std::vector<double> Querytimes;
    std::vector<double> Totaltimes;
    for (std::size_t Repeat = 0; Repeat < Timingrepeats; ++Repeat) {
        const Clock::time_point Start = Clock::now();
        BloomFilter Filter(Config.m, Config.k, Config.Strategy);
        const Clock::time_point Insertstart = Clock::now();
        for (const std::string& Word : Data.Members) {
            Filter.Add(Word);
        }
        const Clock::time_point Querystart = Clock::now();
        ExperimentStats Stats; // Ground truth comes from the dataset lists, not from the filter
        std::size_t Memberprobes = 0;
        std::size_t Nonmemberprobes = 0;
        for (const std::string& Word : Data.Members) {
            const QueryResult Answer = Filter.Inspectquery(Word);
            Stats.Recordresult(true, Answer.Possiblypresent);
            Memberprobes += Answer.Checkedbits;
        }
        for (const std::string& Word : Data.Nonmembers) {
            const QueryResult Answer = Filter.Inspectquery(Word);
            Stats.Recordresult(false, Answer.Possiblypresent);
            Nonmemberprobes += Answer.Checkedbits;
        }
        const Clock::time_point End = Clock::now();
        Inserttimes.push_back(Elapsedms(Insertstart, Querystart));
        Querytimes.push_back(Elapsedms(Querystart, End));
        Totaltimes.push_back(Elapsedms(Start, End));
        if (Repeat == 0) {
            Result.Truepositive = Stats.Gettruepositive();
            Result.Truenegative = Stats.Gettruenegative();
            Result.Falsepositive = Stats.Getfalsepositive();
            Result.Falsenegative = Stats.Getfalsenegative();
            Result.Fpr = Stats.Getfalsepositiverate().value(); // Defined: non-members are not empty
            Result.Fnr = Stats.Getfalsenegativerate().value();
            Result.Setbits = Filter.Getsetbitcount();
            Result.Fillratio = Filter.Getfillratio();
            Result.Storagebytes = Filter.Getstoragebytes();
            Result.Memberprobes = Memberprobes;
            Result.Nonmemberprobes = Nonmemberprobes;
        } else if (Stats.Getfalsepositive() != Result.Falsepositive || Filter.Getsetbitcount() != Result.Setbits) {
            throw std::logic_error("Repeated run gave different counts."); // Must be deterministic
        }
    }
    const std::size_t Queries = Result.Membercount + Result.Nonmembercount;
    const double Load = static_cast<double>(Config.k) * static_cast<double>(Result.Membercount) /
                        static_cast<double>(Config.m);
    Result.Accuracy = static_cast<double>(Result.Truepositive + Result.Truenegative) /
                      static_cast<double>(Queries);
    Result.Theoryfpr = Theoreticalfalsepositiverate(Config.m, Config.k, Result.Membercount);
    Result.Fprgap = Result.Fpr - Result.Theoryfpr;
    Result.Fprci = Wilsoninterval(Result.Falsepositive, Result.Nonmembercount);
    Result.Optimalk = Optimalhashcount(Config.m, Result.Membercount);
    Result.Expectedfill = 1.0 - std::exp(-Load);
    Result.Theorybytes = (Config.m + 7) / 8;
    Result.Insertms = Median(Inserttimes);
    Result.Queryms = Median(Querytimes);
    Result.Totalms = Median(Totaltimes);
    Result.Actualprobes = Result.Memberprobes + Result.Nonmemberprobes;
    Result.Maxprobes = Queries * Config.k;
    Result.Savedprobes = Result.Maxprobes - Result.Actualprobes;
    Result.Savedratio = static_cast<double>(Result.Savedprobes) / static_cast<double>(Result.Maxprobes);
    return Result;
}

// Time: O(total word length + n * k), space: O(k).
PositionStats Analyzepositions(const BloomFilter& Filter, const std::vector<std::string>& Items) {
    PositionStats Stats;
    const std::size_t m = Filter.Getbitarraysize();
    Stats.Expectedevenshare = static_cast<double>((m + 1) / 2) / static_cast<double>(m);
    for (const std::string& Item : Items) {
        std::vector<std::size_t> Indices = Filter.Gethashindices(Item);
        bool Alleven = true;
        for (std::size_t Index : Indices) {
            ++Stats.Totalhits;
            if (Index % 2 == 0) {
                ++Stats.Evenhits;
            } else {
                Alleven = false;
            }
        }
        if (Alleven) {
            ++Stats.Allevenitems;
        }
        std::sort(Indices.begin(), Indices.end());
        const std::size_t Distinct = static_cast<std::size_t>(
            std::unique(Indices.begin(), Indices.end()) - Indices.begin());
        Stats.Repeatedpositions += Indices.size() - Distinct;
    }
    return Stats;
}

Interval Wilsoninterval(std::size_t Successes, std::size_t Trials, double z) {
    if (Trials == 0) {
        throw std::invalid_argument("Wilson interval needs at least one trial.");
    }
    const double Count = static_cast<double>(Trials);
    const double Rate = static_cast<double>(Successes) / Count;
    const double Zsquared = z * z;
    const double Center = (Rate + Zsquared / (2.0 * Count)) / (1.0 + Zsquared / Count);
    const double Half = (z / (1.0 + Zsquared / Count)) *
                        std::sqrt(Rate * (1.0 - Rate) / Count + Zsquared / (4.0 * Count * Count));
    Interval Result;
    Result.Low = std::max(0.0, Center - Half);
    Result.High = std::min(1.0, Center + Half);
    return Result;
}

double Optimalhashcount(std::size_t m, std::size_t n) {
    if (n == 0) {
        throw std::invalid_argument("n must be greater than 0.");
    }
    return static_cast<double>(m) / static_cast<double>(n) * std::log(2.0);
}

// Trial division up to sqrt(Value); fast enough for m up to about 10^12.
bool Isprime(std::size_t Value) {
    if (Value < 2) {
        return false;
    }
    if (Value % 2 == 0) {
        return Value == 2;
    }
    for (std::size_t d = 3; d <= Value / d; d += 2) {
        if (Value % d == 0) {
            return false;
        }
    }
    return true;
}

std::uint64_t Datasetdigest(const Dataset& Data) {
    std::string All;
    for (const std::string& Word : Data.Members) {
        All += Word;
        All += '\n';
    }
    All += '|'; // Separates the two lists
    for (const std::string& Word : Data.Nonmembers) {
        All += Word;
        All += '\n';
    }
    return Fnv1a64(All);
}

std::string Resultcsvheader() {
    return "id,seed,strategy,m,k,n,members,nonmembers,queries,tp,tn,fp,fn,accuracy,"
           "fpr,fpr_ci_low,fpr_ci_high,theory_fpr,fnr,gap_points,k_opt,set_bits,fill_ratio,"
           "expected_fill,theory_bytes,storage_bytes,insert_ms,query_ms,total_ms,"
           "member_probes,nonmember_probes,actual_probes,max_probes,saved_probes,saved_ratio";
}

std::string Resultcsvrow(const ExperimentResult& Result) {
    std::ostringstream Out;
    Out << Result.Config.Id << "," << Result.Seed << "," << Getstrategyname(Result.Config.Strategy) << ","
        << Result.Config.m << "," << Result.Config.k << "," << Result.Membercount << ","
        << Result.Membercount << "," << Result.Nonmembercount << ","
        << Result.Membercount + Result.Nonmembercount << ","
        << Result.Truepositive << "," << Result.Truenegative << ","
        << Result.Falsepositive << "," << Result.Falsenegative << ","
        << Fixed(Result.Accuracy, 6) << "," << Fixed(Result.Fpr, 6) << ","
        << Fixed(Result.Fprci.Low, 6) << "," << Fixed(Result.Fprci.High, 6) << ","
        << Fixed(Result.Theoryfpr, 6) << "," << Fixed(Result.Fnr, 6) << ","
        << Fixed(Result.Fprgap * 100.0, 4) << "," << Fixed(Result.Optimalk, 3) << ","
        << Result.Setbits << "," << Fixed(Result.Fillratio, 6) << "," << Fixed(Result.Expectedfill, 6) << ","
        << Result.Theorybytes << "," << Result.Storagebytes << ","
        << Fixed(Result.Insertms, 3) << "," << Fixed(Result.Queryms, 3) << "," << Fixed(Result.Totalms, 3) << ","
        << Result.Memberprobes << "," << Result.Nonmemberprobes << "," << Result.Actualprobes << ","
        << Result.Maxprobes << "," << Result.Savedprobes << "," << Fixed(Result.Savedratio, 6);
    return Out.str();
}

}
