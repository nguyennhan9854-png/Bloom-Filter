// main.cpp
// BLOOM LAB: console application for the Bloom filter (Week 1 features and the Week 2 lab).

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "BloomFilter.h"
#include "DataGenerator.h"
#include "Experiment.h"
#include "ExperimentStats.h"
#include "HashFunctions.h"
#include "RealDataset.h"

using bloom::BaseHashes;
using bloom::BloomFilter;
using bloom::DEFAULT_HASH_STRATEGY;
using bloom::ExperimentStats;
using bloom::HashStrategy;
using bloom::QueryResult;

namespace {

const std::size_t DEFAULT_BITS = 10;
const std::size_t DEFAULT_HASHES = 3;
const std::string DEFAULT_WORD_FILE = "data/real/words_alpha.txt"; // Week 3 real data, relative to the project folder
const std::size_t MAX_BITS_IN_DEMO = 100000000; // About 12 MB of bits
const std::size_t MAX_HASHES_IN_DEMO = 64;
const std::size_t MAX_EVALUATION_WORDS = 20000; // Small Week 1 experiment only
const std::size_t MAX_EXPERIMENT_WORDS = 200000; // Week 2 lab limit per list
const std::size_t CONSOLE_REPEATS = 3; // Timing repeats in the Week 2 lab (median)
const std::size_t MAX_SEED = 999999999;
const std::size_t BAR_WIDTH = 30;
const std::size_t DENSITY_CELLS = 64;
const int LABEL_WIDTH = 15;
const int WIDE_LABEL_WIDTH = 17;

// Returns false on end of input (Ctrl+Z / Ctrl+D).
bool Readline(const std::string& Prompt, std::string& Line) {
    std::cout << Prompt;
    if (!std::getline(std::cin, Line)) {
        return false;
    }
    return true;
}

std::string Trim(const std::string& Text) {
    const std::string Spaces = " \t\r\n";
    const std::size_t First = Text.find_first_not_of(Spaces);
    if (First == std::string::npos) {
        return "";
    }
    const std::size_t Last = Text.find_last_not_of(Spaces);
    return Text.substr(First, Last - First + 1);
}

// Accept a whole line of digits only, within [Minvalue, Maxvalue].
bool Parsenumber(const std::string& Text, std::size_t Minvalue,
                 std::size_t Maxvalue, std::size_t& Value) {
    const std::string Cleaned = Trim(Text);
    if (Cleaned.empty()) {
        return false;
    }
    for (char c : Cleaned) {
        if (c < '0' || c > '9') {
            return false; // Reject signs, letters and inner spaces
        }
    }
    if (Cleaned.size() > 18) {
        return false; // Too long: parsing could overflow
    }
    std::size_t Parsed = 0;
    std::istringstream Stream(Cleaned);
    Stream >> Parsed;
    if (Parsed < Minvalue || Parsed > Maxvalue) {
        return false;
    }
    Value = Parsed;
    return true;
}

// Ask again until the input is valid; false on end of input.
bool Asknumber(const std::string& Prompt, std::size_t Minvalue,
               std::size_t Maxvalue, std::size_t& Value) {
    std::string Line;
    while (Readline(Prompt, Line)) {
        if (Parsenumber(Line, Minvalue, Maxvalue, Value)) {
            return true;
        }
        std::cout << "  Invalid input. Enter a whole number from " << Minvalue
                  << " to " << Maxvalue << ".\n";
    }
    return false;
}

// Same as Asknumber(), but an empty line selects Defaultvalue.
bool Asknumberdefault(const std::string& Prompt, std::size_t Minvalue, std::size_t Maxvalue,
                      std::size_t Defaultvalue, std::size_t& Value) {
    std::string Line;
    while (Readline(Prompt, Line)) {
        if (Trim(Line).empty()) {
            Value = Defaultvalue;
            return true;
        }
        if (Parsenumber(Line, Minvalue, Maxvalue, Value)) {
            return true;
        }
        std::cout << "  Invalid input. Enter a whole number from " << Minvalue
                  << " to " << Maxvalue << ", or press Enter for " << Defaultvalue << ".\n";
    }
    return false;
}

// Anything except y / yes means No, so data is never erased by accident.
bool Askyesno(const std::string& Prompt) {
    std::string Line;
    if (!Readline(Prompt, Line)) {
        return false;
    }
    const std::string Answer = Trim(Line);
    return Answer == "y" || Answer == "Y" || Answer == "yes" || Answer == "YES";
}

void Printline() {
    std::cout << "========================================\n";
}

void Printwideline() {
    std::cout << std::string(44, '=') << "\n";
}

void Printfield(const std::string& Label, const std::string& Value, int Width = LABEL_WIDTH) {
    std::cout << std::left << std::setw(Width) << Label << std::right << ": " << Value << "\n";
}

std::string Indicestostring(const std::vector<std::size_t>& Indices) {
    std::ostringstream Out;
    Out << "[";
    for (std::size_t i = 0; i < Indices.size(); ++i) {
        if (i > 0) {
            Out << ", ";
        }
        Out << Indices[i];
    }
    Out << "]";
    return Out.str();
}

std::string Percent(double Ratio, int Decimals = 2) {
    std::ostringstream Out;
    Out << std::fixed << std::setprecision(Decimals) << 100.0 * Ratio << "%";
    return Out.str();
}

// An undefined rate is shown as N/A, never as 0%.
std::string Ratetext(const std::optional<double>& Rate, const std::string& Reason) {
    if (!Rate) {
        return "N/A (" + Reason + ")";
    }
    return Percent(*Rate);
}

std::string Fillbar(double Ratio) {
    const std::size_t Filled = static_cast<std::size_t>(Ratio * static_cast<double>(BAR_WIDTH) + 0.5);
    return "[" + std::string(Filled, '#') + std::string(BAR_WIDTH - Filled, '-') + "]";
}

std::string Membershiptext(bool Result) {
    // A positive result does not guarantee membership.
    return Result ? "POSSIBLY PRESENT" : "DEFINITELY NOT PRESENT";
}

// Ground truth comes from the known inserted set, not from the filter.
std::string Outcomelabel(bool Actualmembership, bool Predictedmembership) {
    if (Actualmembership) {
        return Predictedmembership ? "TRUE POSITIVE" : "FALSE NEGATIVE";
    }
    return Predictedmembership ? "FALSE POSITIVE" : "TRUE NEGATIVE";
}

void Printdashboard(const BloomFilter& Filter) {
    std::cout << "\n";
    Printwideline();
    std::cout << "                 BLOOM LAB\n"
              << "      Probabilistic Data Structure\n";
    Printwideline();
    Printfield("Bit array size", std::to_string(Filter.Getbitarraysize()));
    Printfield("Hash count", std::to_string(Filter.Gethashcount()));
    Printfield("Hash strategy", bloom::Getstrategyname(Filter.Gethashstrategy()));
    Printfield("Set bits", std::to_string(Filter.Getsetbitcount()) + " / " +
                               std::to_string(Filter.Getbitarraysize()));
    Printfield("Fill ratio", Percent(Filter.Getfillratio()) + " " + Fillbar(Filter.Getfillratio()));
    Printfield("Insert calls", std::to_string(Filter.Getinsertcount()));
    Printwideline();
    std::cout << "[1] Configure Bloom Filter\n"
              << "[2] Insert Item\n"
              << "[3] Check Membership\n"
              << "[4] Visualize Bit Array\n"
              << "[5] Filter Statistics\n"
              << "[6] Hand-Trace Demonstration\n"
              << "[7] Reset Filter\n"
              << "[8] Membership Evaluation\n"
              << "[9] Experiment Lab (random or real data)\n"
              << "[0] Exit\n";
    Printwideline();
}

// Small arrays: every bit. Large arrays: a density map, never the full array.
void Printbitarray(const BloomFilter& Filter) {
    const std::size_t m = Filter.Getbitarraysize();
    if (m <= BloomFilter::MAX_DISPLAY_BITS) {
        const std::string Bitstring = Filter.Getbitarraystring();
        std::cout << "  Index | Bits (1 = set)\n";
        for (std::size_t Start = 0; Start < m; Start += 10) {
            std::cout << "  " << std::setw(5) << Start << " | " << Bitstring.substr(Start, 10) << "\n";
        }
        return;
    }
    const std::string Levels = " .:-=+*#%@";
    std::string Map;
    for (std::size_t c = 0; c < DENSITY_CELLS; ++c) {
        const std::size_t First = c * m / DENSITY_CELLS;
        const std::size_t Last = (c + 1) * m / DENSITY_CELLS;
        std::size_t Ones = 0;
        for (std::size_t i = First; i < Last; ++i) {
            Ones += Filter.Getbit(i) ? 1 : 0;
        }
        const double Ratio = Last > First ? static_cast<double>(Ones) / static_cast<double>(Last - First) : 0.0;
        std::size_t Level = static_cast<std::size_t>(Ratio * 9.0 + 0.5);
        if (Ones > 0 && Level == 0) {
            Level = 1; // Any set bit is visible
        }
        Map.push_back(Levels[Level]);
    }
    std::cout << "  Bit array has " << m << " bits; only arrays up to "
              << BloomFilter::MAX_DISPLAY_BITS << " bits are printed in full.\n"
              << "  Density map (" << DENSITY_CELLS << " segments, ' ' = no set bit, '.' = few ... '@' = full):\n"
              << "  |" << Map << "|\n";
}

void Printstatistics(const BloomFilter& Filter) {
    const double Fill = Filter.Getfillratio();
    double Estimate = 1.0;
    for (std::size_t i = 0; i < Filter.Gethashcount(); ++i) {
        Estimate *= Fill;
    }
    Printfield("Bit array size", std::to_string(Filter.Getbitarraysize()) + " bits (~" +
                                     std::to_string((Filter.Getbitarraysize() + 7) / 8) + " bytes)");
    Printfield("Hash count", std::to_string(Filter.Gethashcount()));
    Printfield("Hash strategy", bloom::Getstrategyname(Filter.Gethashstrategy()));
    Printfield("Set bits", std::to_string(Filter.Getsetbitcount()));
    Printfield("Fill ratio", Percent(Fill) + " " + Fillbar(Fill));
    Printfield("Insert calls", std::to_string(Filter.Getinsertcount()) + " (Add() calls, repeats included)");
    // fill^k assumes independent uniform probes, so it is only an estimate.
    Printfield("Estimated FPR", "~" + Percent(Estimate, 4) + " (fill ratio ^ k)");
}

void Traceinsert(BloomFilter& Filter, const std::string& Word) {
    const BaseHashes Base = Filter.Getbasehashes(Word);
    std::cout << "  add(\"" << Word << "\"): h1 = " << Base.H1 << ", h2 = " << Base.H2
              << ", indices = " << Indicestostring(Filter.Gethashindices(Word)) << "\n";
    Filter.Add(Word);
    std::cout << "    bits after insert: " << Filter.Getbitarraystring() << "\n";
}

void Tracequery(const BloomFilter& Filter, const std::string& Word) {
    const BaseHashes Base = Filter.Getbasehashes(Word);
    std::cout << "  might_contain(\"" << Word << "\"): h1 = " << Base.H1
              << ", h2 = " << Base.H2
              << ", indices = " << Indicestostring(Filter.Gethashindices(Word))
              << " -> " << Membershiptext(Filter.Mightcontain(Word)) << "\n";
}

std::string Asciitext(const std::string& Word) {
    std::ostringstream Out;
    for (std::size_t i = 0; i < Word.size(); ++i) {
        Out << (i > 0 ? " " : "") << Word[i] << "=" << static_cast<int>(static_cast<unsigned char>(Word[i]));
    }
    return Out.str();
}

// Shows every value a student computes by hand: ASCII, h1, h2, start, step, indices.
void Tracehandinsert(BloomFilter& Filter, const std::string& Word) {
    const BaseHashes Base = Filter.Getbasehashes(Word);
    const std::uint64_t m = Filter.Getbitarraysize();
    std::uint64_t Step = Base.H2 % m;
    if (Step == 0) {
        Step = 1;
    }
    std::cout << "  add(\"" << Word << "\")\n"
              << "    ASCII          : " << Asciitext(Word) << "\n"
              << "    h1, h2         : " << Base.H1 << ", " << Base.H2 << "\n"
              << "    start, step    : " << Base.H1 % m << ", " << Step << "\n"
              << "    indices        : " << Indicestostring(Filter.Gethashindices(Word)) << "\n";
    Filter.Add(Word);
    std::cout << "    bits after     : " << Filter.Getbitarraystring() << "\n";
}

void Tracehandquery(const BloomFilter& Filter, const std::string& Word, bool Actualmembership,
                    ExperimentStats& Stats) {
    const QueryResult Result = Filter.Inspectquery(Word);
    Stats.Recordresult(Actualmembership, Result.Possiblypresent);
    std::cout << "  query(\"" << Word << "\"): indices " << Indicestostring(Filter.Gethashindices(Word))
              << ", checked " << Result.Checkedbits << "/" << Filter.Gethashcount() << " -> "
              << Membershiptext(Result.Possiblypresent) << " | inserted: "
              << (Actualmembership ? "yes" : "no") << " -> "
              << Outcomelabel(Actualmembership, Result.Possiblypresent) << "\n";
}

// Week 2 hand traces. Expected values: docs/week2/Hand_Trace_Answer_Key.md.
void Runweek2traces() {
    Printline();
    std::cout << "PART D (WEEK 2, NHAN): TOY HASH, m = 13, k = 4, EARLY EXIT\n"
              << "  Insert: hat, ram. Query: hat, ink, jam, map, box, pen.\n";
    Printline();
    BloomFilter Earlyexit(13, 4, HashStrategy::TOY);
    ExperimentStats Earlystats;
    std::cout << "  Initial bits     : " << Earlyexit.Getbitarraystring() << "\n";
    Tracehandinsert(Earlyexit, "hat");
    Tracehandinsert(Earlyexit, "ram");
    std::cout << "\n";
    std::size_t Probes = 0;
    std::size_t Queries = 0;
    for (const std::string Word : {"hat", "ink", "jam", "map", "box", "pen"}) {
        Tracehandquery(Earlyexit, Word, Word == "hat", Earlystats);
        Probes += Earlyexit.Inspectquery(Word).Checkedbits;
        ++Queries;
    }
    const std::size_t Maxprobes = Queries * Earlyexit.Gethashcount();
    std::cout << "\n  Probes used = " << Probes << ", without early exit = " << Queries << " x "
              << Earlyexit.Gethashcount() << " = " << Maxprobes << ", saved = " << Maxprobes - Probes << " ("
              << Percent(static_cast<double>(Maxprobes - Probes) / static_cast<double>(Maxprobes), 1) << ")\n"
              << "  Note: \"pen\" was never inserted but all 4 bits are 1: a false positive.\n";
    Printline();
    std::cout << "\n";
    Printline();
    std::cout << "PART E (WEEK 2, LUAN): TOY HASH, m = 17, k = 3, MEASURED VS THEORY\n"
              << "  Insert: cow, hen, owl, yak. Query them and elk, emu, ape, ewe.\n";
    Printline();
    BloomFilter Animals(17, 3, HashStrategy::TOY);
    ExperimentStats Stats;
    std::cout << "  Initial bits     : " << Animals.Getbitarraystring() << "\n";
    for (const std::string Word : {"cow", "hen", "owl", "yak"}) {
        Tracehandinsert(Animals, Word);
    }
    std::cout << "\n";
    for (const std::string Word : {"cow", "hen", "owl", "yak"}) {
        Tracehandquery(Animals, Word, true, Stats);
    }
    for (const std::string Word : {"elk", "emu", "ape", "ewe"}) {
        Tracehandquery(Animals, Word, false, Stats);
    }
    const double Theory = bloom::Theoreticalfalsepositiverate(17, 3, 4);
    std::cout << "\n  TP = " << Stats.Gettruepositive() << ", TN = " << Stats.Gettruenegative()
              << ", FP = " << Stats.Getfalsepositive() << ", FN = " << Stats.Getfalsenegative() << "\n"
              << "  FPR = " << Stats.Getfalsepositive() << " / " << Stats.Getnonmemberqueries() << " = "
              << Ratetext(Stats.Getfalsepositiverate(), "no non-members") << ", FNR = "
              << Ratetext(Stats.Getfalsenegativerate(), "no members") << "\n"
              << "  Fill ratio = " << Animals.Getsetbitcount() << " / 17 = " << Percent(Animals.Getfillratio()) << "\n"
              << "  Theory FPR ~= (1 - e^(-3 * 4 / 17))^3 = " << Percent(Theory) << "\n"
              << "  Note: 1 false positive in only 4 non-members gives 25%; one query more or less\n"
              << "        changes the rate by 25 points, so a tiny sample cannot match the theory.\n";
    Printline();
}


// Fixed hand-trace examples; expected values are listed in docs/Hand_Trace.md.
void Runhandtrace() {
    Printline();
    std::cout << "PART A: TOY HASH (for calculation by hand)\n";
    std::cout << "  m = 10, k = 3\n";
    std::cout << "  h1 = sum of ASCII codes\n";
    std::cout << "  h2 = 1 + (ASCII code of first character mod 7)\n";
    std::cout << "  index(i) = (h1 mod m + i * step) mod m, step = h2 mod m (0 -> 1)\n";
    Printline();
    BloomFilter Toy(10, 3, &bloom::Toybasehashes);
    std::cout << "  Initial bits     : " << Toy.Getbitarraystring() << "\n";
    Traceinsert(Toy, "cat");
    Traceinsert(Toy, "dog");
    std::cout << "\n  Inserted: cat, dog\n";
    Tracequery(Toy, "cat"); // Member
    Tracequery(Toy, "dog"); // Member
    Tracequery(Toy, "fox"); // True negative
    Tracequery(Toy, "pig"); // True negative
    Tracequery(Toy, "sun"); // False positive (never inserted)
    std::cout << "  Note: \"sun\" was never inserted, so POSSIBLY PRESENT is a false positive.\n";
    std::cout << "  Note: \"fox\" has step 5 and m = 10, so its indices repeat (3, 8, 3).\n";
    std::cout << "\n";
    Printline();
    std::cout << "PART B: PRODUCTION HASH (FNV-1a 64 + DJB2 64)\n";
    std::cout << "  m = 10, k = 3. Values checked with an independent script.\n";
    Printline();
    BloomFilter Real(10, 3, HashStrategy::STANDARD); // Part B traces the Standard baseline
    std::cout << "  Initial bits     : " << Real.Getbitarraystring() << "\n";
    Traceinsert(Real, "cat");
    Traceinsert(Real, "dog");
    std::cout << "\n  Inserted: cat, dog\n";
    Tracequery(Real, "cat");
    Tracequery(Real, "dog");
    Tracequery(Real, "fox"); // True negative
    Tracequery(Real, "sun"); // True negative
    Tracequery(Real, "acb"); // False positive (never inserted)
    std::cout << "  Note: \"acb\" was never inserted, so POSSIBLY PRESENT is a false positive.\n";
    std::cout << "  Note: \"cat\" has step 5 and m = 10, so it uses only 2 distinct bits (1, 6).\n";
    Printline();
    std::cout << "\n";
    Printline();
    std::cout << "PART C: TOY HASH, m = 11, k = 3 (student verification)\n";
    std::cout << "  Insert: ant, bee. Query: ant, bee, atn, fox.\n";
    Printline();
    BloomFilter Studenttoy(11, 3, HashStrategy::TOY);
    ExperimentStats Stats;
    std::cout << "  Initial bits     : " << Studenttoy.Getbitarraystring() << "\n";
    Tracehandinsert(Studenttoy, "ant");
    Tracehandinsert(Studenttoy, "bee");
    std::cout << "\n";
    Tracehandquery(Studenttoy, "ant", true, Stats);
    Tracehandquery(Studenttoy, "bee", true, Stats);
    Tracehandquery(Studenttoy, "atn", false, Stats); // Same letters as "ant": full collision
    Tracehandquery(Studenttoy, "fox", false, Stats); // Stops at the second probe
    std::cout << "\n  TP = " << Stats.Gettruepositive() << ", TN = " << Stats.Gettruenegative()
              << ", FP = " << Stats.Getfalsepositive() << ", FN = " << Stats.Getfalsenegative() << "\n"
              << "  FPR = FP / (FP + TN) = " << Stats.Getfalsepositive() << " / "
              << Stats.Getnonmemberqueries() << " = "
              << Ratetext(Stats.Getfalsepositiverate(), "no non-members") << "\n"
              << "  Note: \"atn\" has the same letters and first letter as \"ant\", so the toy hash gives\n"
              << "        identical h1 and h2. This is a hash collision, not a filter error.\n";
    Printline();
    std::cout << "\n";
    Runweek2traces();
}

// A new size or hash strategy needs a new bit array: old bits were placed by the old hash,
// so keeping them would cause false negatives.
void Configurefilter(std::unique_ptr<BloomFilter>& Filter) {
    if (Filter->Getinsertcount() > 0) {
        std::cout << "  WARNING: configuring creates a new, empty filter.\n"
                  << "  The current filter (" << Filter->Getinsertcount()
                  << " insert calls) will be erased.\n";
        if (!Askyesno("  Continue? [y/N]: ")) {
            std::cout << "  Configuration unchanged.\n";
            return;
        }
    }
    std::size_t m = 0;
    std::size_t k = 0;
    std::size_t Choice = 0;
    if (!Asknumber("  Bit array size m (1-" + std::to_string(MAX_BITS_IN_DEMO) + "): ",
                   1, MAX_BITS_IN_DEMO, m)) {
        return;
    }
    if (!Asknumber("  Hash count k (1-" + std::to_string(MAX_HASHES_IN_DEMO) + "): ",
                   1, MAX_HASHES_IN_DEMO, k)) {
        return;
    }
    std::cout << "  Hash strategy:\n"
              << "    [1] Standard - FNV-1a + DJB2 (baseline)\n"
              << "    [2] Mixed    - improved hash distribution (default since Week 3)\n"
              << "    [3] Toy      - educational hand-trace demonstration\n";
    if (!Asknumber("  Select strategy (1-3): ", 1, 3, Choice)) {
        return;
    }
    const HashStrategy Strategies[] = {HashStrategy::STANDARD, HashStrategy::MIXED, HashStrategy::TOY};
    Filter = std::make_unique<BloomFilter>(m, k, Strategies[Choice - 1]);
    std::cout << "  New filter: m = " << m << ", k = " << k << ", "
              << bloom::Getstrategyname(Filter->Gethashstrategy()) << ". All bits are 0.\n";
}

void Insertitem(BloomFilter& Filter) {
    std::string Item;
    if (!Readline("  Item to insert: ", Item)) {
        return;
    }
    const std::size_t Setbefore = Filter.Getsetbitcount();
    const std::vector<std::size_t> Indices = Filter.Gethashindices(Item);
    Filter.Add(Item);
    const std::size_t Newbits = Filter.Getsetbitcount() - Setbefore;
    Printfield("Item", "\"" + Item + "\"");
    Printfield("Hash indices", Indicestostring(Indices));
    Printfield("New bits set", std::to_string(Newbits) + " of " + std::to_string(Indices.size()) + " positions");
    if (Newbits == 0) {
        std::cout << "  All positions were already 1 (repeated item or overlapping items).\n";
    }
    if (Filter.Getbitarraysize() <= BloomFilter::MAX_DISPLAY_BITS) {
        Printfield("Bits", Filter.Getbitarraystring());
    }
}

// Query Trace: the result comes from Inspectquery(); the full index list is for display only.
void Checkitem(const BloomFilter& Filter) {
    std::string Item;
    if (!Readline("  Item to check: ", Item)) {
        return;
    }
    const QueryResult Result = Filter.Inspectquery(Item);
    const std::vector<std::size_t> Indices = Filter.Gethashindices(Item);
    const std::size_t k = Filter.Gethashcount();
    std::string Probed = "[";
    for (std::size_t i = 0; i < Indices.size(); ++i) {
        Probed += (i > 0 ? ", " : "");
        Probed += i < Result.Checkedbits ? (Filter.Getbit(Indices[i]) ? "1" : "0") : "-";
    }
    Probed += "]";
    std::string Earlyexit;
    if (Result.Possiblypresent) {
        Earlyexit = "NO (all " + std::to_string(k) + " probed bits are 1)";
    } else if (Result.Checkedbits < k) {
        Earlyexit = "YES (zero bit at probe " + std::to_string(Result.Checkedbits) + ")";
    } else {
        Earlyexit = "NO (zero bit at the last probe)"; // Negative, but nothing was saved
    }
    std::cout << "  ------------- QUERY TRACE -------------\n";
    Printfield("Item", "\"" + Item + "\"");
    Printfield("Hash strategy", bloom::Getstrategyname(Filter.Gethashstrategy()));
    Printfield("Hash indices", Indicestostring(Indices));
    Printfield("Probed bits", Probed + "  (- = not checked)");
    Printfield("Checked probes", std::to_string(Result.Checkedbits) + " / " + std::to_string(k));
    Printfield("Early exit", Earlyexit);
    Printfield("Saved probes", std::to_string(k - Result.Checkedbits));
    Printfield("Result", Result.Possiblypresent ? "POSSIBLY PRESENT (may be a false positive)"
                                                : "DEFINITELY NOT PRESENT");
}

void Resetfilter(BloomFilter& Filter) {
    if (Filter.Getinsertcount() > 0) {
        std::cout << "  WARNING: this erases all " << Filter.Getinsertcount() << " insert calls.\n";
        if (!Askyesno("  Reset the filter? [y/N]: ")) {
            std::cout << "  Reset cancelled.\n";
            return;
        }
    }
    Filter.Clear();
    std::cout << "  Filter reset. All bits are 0. m, k and the hash strategy are kept.\n";
}

// Uses its own filter, so the user's main filter is never changed.
void Membershipevaluation(const BloomFilter& Current) {
    std::size_t Membercount = 0;
    std::size_t Nonmembercount = 0;
    std::size_t Seed = 0;
    std::cout << "  Settings from the current filter: m = " << Current.Getbitarraysize()
              << ", k = " << Current.Gethashcount() << ", "
              << bloom::Getstrategyname(Current.Gethashstrategy()) << ".\n"
              << "  A separate filter is used; the main filter is not changed.\n";
    const std::string Limit = std::to_string(MAX_EVALUATION_WORDS);
    if (!Asknumberdefault("  Members (1-" + Limit + ", Enter = 100): ", 1, MAX_EVALUATION_WORDS, 100, Membercount) ||
        !Asknumberdefault("  Non-members (0-" + Limit + ", Enter = 100): ", 0, MAX_EVALUATION_WORDS, 100, Nonmembercount) ||
        !Asknumberdefault("  Seed (0-" + std::to_string(MAX_SEED) + ", Enter = 42): ", 0, MAX_SEED, 42, Seed)) {
        return;
    }
    // Fixed seed and disjoint sets give a known, reproducible ground truth.
    const bloom::Dataset Data = bloom::DataGenerator(Seed).Generate(Membercount, Nonmembercount);
    BloomFilter Testfilter(Current.Getbitarraysize(), Current.Gethashcount(), Current.Gethashstrategy());
    for (const std::string& Word : Data.Members) {
        Testfilter.Add(Word);
    }
    const ExperimentStats Stats = bloom::Evaluatemembership(Testfilter, Data);
    const double Theory = bloom::Theoreticalfalsepositiverate(Testfilter.Getbitarraysize(),
                                                              Testfilter.Gethashcount(), Membercount);
    Printwideline();
    std::cout << "          MEMBERSHIP EVALUATION\n";
    Printwideline();
    Printfield("Members", std::to_string(Data.Members.size()), WIDE_LABEL_WIDTH);
    Printfield("Non-members", std::to_string(Data.Nonmembers.size()), WIDE_LABEL_WIDTH);
    Printfield("Dataset check", bloom::DataGenerator::Isvaliddataset(Data) ? "distinct, disjoint" : "INVALID",
               WIDE_LABEL_WIDTH);
    Printfield("Total queries", std::to_string(Stats.Gettotalqueries()), WIDE_LABEL_WIDTH);
    Printfield("True Positive", std::to_string(Stats.Gettruepositive()), WIDE_LABEL_WIDTH);
    Printfield("True Negative", std::to_string(Stats.Gettruenegative()), WIDE_LABEL_WIDTH);
    Printfield("False Positive", std::to_string(Stats.Getfalsepositive()), WIDE_LABEL_WIDTH);
    Printfield("False Negative", std::to_string(Stats.Getfalsenegative()), WIDE_LABEL_WIDTH);
    Printfield("Actual FPR", Ratetext(Stats.Getfalsepositiverate(), "no non-members") + "  = FP / (FP + TN)",
               WIDE_LABEL_WIDTH);
    Printfield("Actual FNR", Ratetext(Stats.Getfalsenegativerate(), "no members") + "  = FN / (FN + TP)",
               WIDE_LABEL_WIDTH);
    Printfield("Theoretical FPR", "~" + Percent(Theory, 3) + "  (1 - e^(-kn/m))^k, n = members", WIDE_LABEL_WIDTH);
    Printfield("Set bits", std::to_string(Testfilter.Getsetbitcount()) + " / " +
                               std::to_string(Testfilter.Getbitarraysize()), WIDE_LABEL_WIDTH);
    Printfield("Fill ratio", Percent(Testfilter.Getfillratio()) + " " + Fillbar(Testfilter.Getfillratio()),
               WIDE_LABEL_WIDTH);
    Printwideline();
    std::cout << "  Small single-seed run to check the module; the large experiments are in option 9.\n";
    if (Current.Gethashstrategy() == HashStrategy::TOY) {
        std::cout << "  Toy hashing has poor distribution; expect an FPR far above theory.\n";
    }
}


std::string Strategymenutext() {
    return "    [1] Standard - FNV-1a + DJB2 (baseline, kept for comparison)\n"
           "    [2] Mixed    - fmix64 of both hashes (default since Week 3)\n";
}

bool Askstrategy(HashStrategy& Strategy) {
    std::size_t Choice = 0;
    std::cout << "  Hash strategy (Toy is for hand traces only):\n" << Strategymenutext();
    if (!Asknumber("  Select strategy (1-2): ", 1, 2, Choice)) {
        return false;
    }
    Strategy = Choice == 1 ? HashStrategy::STANDARD : HashStrategy::MIXED;
    return true;
}

void Printexperiment(const bloom::ExperimentResult& Result) {
    Printwideline();
    std::cout << "  EXPERIMENT " << Result.Config.Id << " - " << bloom::Getstrategyname(Result.Config.Strategy) << "\n";
    Printwideline();
    Printfield("m, k, n", std::to_string(Result.Config.m) + ", " + std::to_string(Result.Config.k) + ", " +
                              std::to_string(Result.Membercount), WIDE_LABEL_WIDTH);
    Printfield("Seed", std::to_string(Result.Seed), WIDE_LABEL_WIDTH);
    Printfield("Queries", std::to_string(Result.Membercount + Result.Nonmembercount) + " (" +
                              std::to_string(Result.Membercount) + " members, " +
                              std::to_string(Result.Nonmembercount) + " non-members)", WIDE_LABEL_WIDTH);
    Printfield("TP / TN / FP / FN", std::to_string(Result.Truepositive) + " / " + std::to_string(Result.Truenegative) +
                                        " / " + std::to_string(Result.Falsepositive) + " / " +
                                        std::to_string(Result.Falsenegative), WIDE_LABEL_WIDTH);
    Printfield("Accuracy", Percent(Result.Accuracy, 3), WIDE_LABEL_WIDTH);
    Printfield("Measured FPR", Percent(Result.Fpr, 3) + "  95% CI [" + Percent(Result.Fprci.Low, 3) + ", " +
                                   Percent(Result.Fprci.High, 3) + "]", WIDE_LABEL_WIDTH);
    Printfield("Theoretical FPR", "~" + Percent(Result.Theoryfpr, 3) + "  (1 - e^(-kn/m))^k", WIDE_LABEL_WIDTH);
    std::ostringstream Gap;
    Gap << std::fixed << std::setprecision(3) << Result.Fprgap * 100.0 << " percentage points";
    Printfield("Gap", Gap.str(), WIDE_LABEL_WIDTH);
    Printfield("FNR", Percent(Result.Fnr, 3), WIDE_LABEL_WIDTH);
    std::ostringstream Optimal;
    Optimal << std::fixed << std::setprecision(2) << Result.Optimalk << "  (m / n) ln 2";
    Printfield("Optimal k", Optimal.str(), WIDE_LABEL_WIDTH);
    Printfield("Set bits", std::to_string(Result.Setbits) + " / " + std::to_string(Result.Config.m), WIDE_LABEL_WIDTH);
    Printfield("Fill ratio", Percent(Result.Fillratio) + " (expected " + Percent(Result.Expectedfill) + ")",
               WIDE_LABEL_WIDTH);
    Printfield("Early exit", std::to_string(Result.Actualprobes) + " of " + std::to_string(Result.Maxprobes) +
                                 " probes, saved " + Percent(Result.Savedratio, 1), WIDE_LABEL_WIDTH);
    std::ostringstream Time;
    Time << std::fixed << std::setprecision(3) << "insert " << Result.Insertms << " ms, query "
         << Result.Queryms << " ms, total " << Result.Totalms << " ms";
    Printfield("Time (median)", Time.str(), WIDE_LABEL_WIDTH);
    Printfield("Memory", std::to_string(Result.Theorybytes) + " bytes for m bits, " +
                             std::to_string(Result.Storagebytes) + " bytes reserved", WIDE_LABEL_WIDTH);
    Printwideline();
}

// Week 3: real words from a file, split with the seed into members and non-members.
bloom::Dataset Loadrealdataset(std::size_t Members, std::size_t Nonmembers, std::size_t Seed) {
    std::string Path;
    if (!Readline("  Word list file (Enter = " + DEFAULT_WORD_FILE + "): ", Path)) {
        return bloom::Dataset{};
    }
    Path = Trim(Path).empty() ? DEFAULT_WORD_FILE : Trim(Path);
    bloom::WordlistStats Stats;
    std::vector<std::string> Words;
    try {
        Words = bloom::Loadwordlist(Path, Stats);
    } catch (const std::runtime_error& Error) {
        throw std::runtime_error(std::string(Error.what()) + " (run from the project folder or type the full path; download the word list with python tools/get_real_dataset.py)");
    }
    std::cout << "  Read " << Stats.Linesread << " lines: " << Stats.Keptwords << " distinct words kept, "
              << Stats.Emptylines << " empty, " << Stats.Invalidlines << " invalid, " << Stats.Duplicatelines
              << " duplicates.\n";
    if (Words.size() < Members + Nonmembers) {
        throw std::runtime_error("the file has " + std::to_string(Words.size()) + " distinct words, but " +
                                 std::to_string(Members) + " + " + std::to_string(Nonmembers) + " are needed");
    }
    bloom::Dataset Data = bloom::Splitwords(Words, Members, Nonmembers, Seed);
    if (!bloom::DataGenerator::Isvaliddataset(Data)) {
        throw std::runtime_error("Real dataset split is not distinct and disjoint.");
    }
    std::cout << "  Dataset ok: " << Data.Members.size() << " real members, " << Data.Nonmembers.size()
              << " real non-members, no overlap.\n";
    return Data;
}

bloom::Dataset Askdataset(std::size_t& Seed) {
    std::size_t Source = 0;
    std::size_t Members = 0;
    std::size_t Nonmembers = 0;
    const std::string Limit = std::to_string(MAX_EXPERIMENT_WORDS);
    if (!Asknumberdefault("  Data: [1] random strings (Week 2)  [2] real word list file (Week 3)  (Enter = 1): ",
                          1, 2, 1, Source) ||
        !Asknumberdefault("  Members n (1-" + Limit + ", Enter = 50000): ", 1, MAX_EXPERIMENT_WORDS, 50000,
                          Members) ||
        !Asknumberdefault("  Non-members (1-" + Limit + ", Enter = 50000): ", 1, MAX_EXPERIMENT_WORDS, 50000,
                          Nonmembers) ||
        !Asknumberdefault("  Seed (0-" + std::to_string(MAX_SEED) + ", Enter = 42): ", 0, MAX_SEED, 42, Seed)) {
        return bloom::Dataset{};
    }
    if (Source == 2) {
        return Loadrealdataset(Members, Nonmembers, Seed);
    }
    std::cout << "  Generating and checking the dataset...\n";
    bloom::Dataset Data = bloom::DataGenerator(Seed).Generate(Members, Nonmembers);
    if (!bloom::DataGenerator::Isvaliddataset(Data)) {
        throw std::runtime_error("Generated dataset is not distinct and disjoint.");
    }
    std::cout << "  Dataset ok: " << Data.Members.size() << " distinct members, " << Data.Nonmembers.size()
              << " distinct non-members, no overlap.\n";
    return Data;
}

void Runoneexperiment(std::vector<bloom::ExperimentResult>& Results) {
    std::size_t Choice = 0;
    std::cout << "  Settings:\n";
    const std::vector<bloom::ExperimentConfig> Suite = bloom::Week2suite(HashStrategy::STANDARD);
    for (std::size_t i = 0; i < Suite.size(); ++i) {
        std::cout << "    [" << i + 1 << "] " << Suite[i].Id << "  m = " << Suite[i].m << ", k = " << Suite[i].k << "\n";
    }
    std::cout << "    [9] Custom m and k\n";
    if (!Asknumber("  Select (1-9): ", 1, 9, Choice)) {
        return;
    }
    bloom::ExperimentConfig Config;
    if (Choice == 9) {
        Config.Id = "CUSTOM";
        if (!Asknumber("  m (1-" + std::to_string(MAX_BITS_IN_DEMO) + "): ", 1, MAX_BITS_IN_DEMO, Config.m) ||
            !Asknumber("  k (1-" + std::to_string(MAX_HASHES_IN_DEMO) + "): ", 1, MAX_HASHES_IN_DEMO, Config.k)) {
            return;
        }
    } else {
        Config = Suite[Choice - 1];
    }
    if (!Askstrategy(Config.Strategy)) {
        return;
    }
    std::size_t Seed = 0;
    const bloom::Dataset Data = Askdataset(Seed);
    if (Data.Members.empty()) {
        return;
    }
    Results.push_back(bloom::Runexperiment(Config, Data, Seed, CONSOLE_REPEATS));
    Printexperiment(Results.back());
}

void Runsuite(std::vector<bloom::ExperimentResult>& Results) {
    HashStrategy Strategy = DEFAULT_HASH_STRATEGY;
    if (!Askstrategy(Strategy)) {
        return;
    }
    std::size_t Seed = 0;
    const bloom::Dataset Data = Askdataset(Seed);
    if (Data.Members.empty()) {
        return;
    }
    Printwideline();
    std::cout << "  SUITE E01-E08 - " << bloom::Getstrategyname(Strategy) << ", seed " << Seed << "\n";
    Printwideline();
    std::cout << "  ID   m        k   FP      measured  theory    fill     saved   time ms\n";
    for (const bloom::ExperimentConfig& Config : bloom::Week2suite(Strategy)) {
        Results.push_back(bloom::Runexperiment(Config, Data, Seed, CONSOLE_REPEATS));
        const bloom::ExperimentResult& R = Results.back();
        std::cout << "  " << std::left << std::setw(5) << R.Config.Id << std::setw(9) << R.Config.m << std::setw(4)
                  << R.Config.k << std::setw(8) << R.Falsepositive << std::setw(10) << Percent(R.Fpr, 3)
                  << std::setw(10) << Percent(R.Theoryfpr, 3) << std::setw(9) << Percent(R.Fillratio, 1)
                  << std::setw(8) << Percent(R.Savedratio, 1) << std::fixed << std::setprecision(2)
                  << R.Totalms << std::right << "\n";
    }
    Printwideline();
    std::cout << "  Results kept for export (option 4). FN must be 0 in every row.\n";
}

void Runhashcomparison(std::vector<bloom::ExperimentResult>& Results) {
    std::size_t Seed = 0;
    const bloom::Dataset Data = Askdataset(Seed);
    if (Data.Members.empty()) {
        return;
    }
    std::size_t Primem = 500000;
    while (!bloom::Isprime(Primem)) {
        ++Primem;
    }
    Printwideline();
    std::cout << "  HASH COMPARISON, k = 7, seed " << Seed << " (prime m = " << Primem << ")\n";
    Printwideline();
    std::cout << "  hash      m        measured  theory    even hits  all-even items\n";
    for (std::size_t m : {static_cast<std::size_t>(500000), Primem}) {
        for (HashStrategy Strategy : {HashStrategy::STANDARD, HashStrategy::MIXED}) {
            const bloom::ExperimentConfig Config{m % 2 == 0 ? "H-EVEN" : "H-PRIME", m, 7, Strategy};
            Results.push_back(bloom::Runexperiment(Config, Data, Seed, 1));
            const bloom::ExperimentResult& R = Results.back();
            const BloomFilter Filter(m, 7, Strategy);
            const bloom::PositionStats P = bloom::Analyzepositions(Filter, Data.Members);
            std::cout << "  " << std::left << std::setw(10) << (Strategy == HashStrategy::STANDARD ? "Standard" : "Mixed")
                      << std::setw(9) << m << std::setw(10) << Percent(R.Fpr, 3) << std::setw(10)
                      << Percent(R.Theoryfpr, 3) << std::setw(11)
                      << Percent(static_cast<double>(P.Evenhits) / static_cast<double>(P.Totalhits), 1)
                      << P.Allevenitems << std::right << "\n";
        }
    }
    Printwideline();
    std::cout << "  Even hits near 50% means the positions are spread over odd and even bits.\n"
              << "  Standard with even m puts about 71% of the hits on even bits (parity link).\n";
}

void Exportresults(const std::vector<bloom::ExperimentResult>& Results) {
    if (Results.empty()) {
        std::cout << "  No results yet. Run an experiment first.\n";
        return;
    }
    std::string Path;
    if (!Readline("  File name (Enter = week2_console_results.csv): ", Path)) {
        return;
    }
    Path = Trim(Path);
    if (Path.empty()) {
        Path = "week2_console_results.csv";
    }
    std::ofstream Out(Path, std::ios::binary);
    Out << bloom::Resultcsvheader() << "\n";
    for (const bloom::ExperimentResult& Result : Results) {
        Out << bloom::Resultcsvrow(Result) << "\n";
    }
    if (!Out) {
        std::cout << "  Could not write " << Path << ".\n";
        return;
    }
    std::cout << "  Saved " << Results.size() << " rows to " << Path << ".\n";
}

// Week 2 menu. Uses separate filters; the main filter of the dashboard is not changed.
void Week2lab() {
    std::vector<bloom::ExperimentResult> Results;
    while (true) {
        std::cout << "\n";
        Printwideline();
        std::cout << "     EXPERIMENT LAB (WEEK 2 RANDOM, WEEK 3 REAL DATA)\n";
        Printwideline();
        std::cout << "[1] Run one experiment (preset or custom m, k)\n"
                  << "[2] Run suite E01-E08 (theory vs measured)\n"
                  << "[3] Hash strategy comparison (even vs prime m)\n"
                  << "[4] Export results of this session to CSV\n"
                  << "[0] Back to the main menu\n";
        Printwideline();
        std::size_t Choice = 0;
        if (!Asknumber("Select an option: ", 0, 4, Choice) || Choice == 0) {
            return;
        }
        try {
            if (Choice == 1) {
                Runoneexperiment(Results);
            } else if (Choice == 2) {
                Runsuite(Results);
            } else if (Choice == 3) {
                Runhashcomparison(Results);
            } else {
                Exportresults(Results);
            }
        } catch (const std::exception& Error) {
            std::cout << "  Error: " << Error.what() << "\n";
        }
    }
}

}

int main() {
    std::unique_ptr<BloomFilter> Filter =
        std::make_unique<BloomFilter>(DEFAULT_BITS, DEFAULT_HASHES, DEFAULT_HASH_STRATEGY);
    while (true) {
        Printdashboard(*Filter);
        std::size_t Choice = 0;
        if (!Asknumber("Select an option: ", 0, 9, Choice)) {
            std::cout << "\nEnd of input. Goodbye.\n";
            return 0;
        }
        try {
            switch (Choice) {
                case 1:
                    Configurefilter(Filter);
                    break;
                case 2:
                    Insertitem(*Filter);
                    break;
                case 3:
                    Checkitem(*Filter);
                    break;
                case 4:
                    Printbitarray(*Filter);
                    break;
                case 5:
                    Printstatistics(*Filter);
                    break;
                case 6:
                    Runhandtrace();
                    break;
                case 7:
                    Resetfilter(*Filter);
                    break;
                case 8:
                    Membershipevaluation(*Filter);
                    break;
                case 9:
                    Week2lab();
                    break;
                case 0:
                    std::cout << "Goodbye.\n";
                    return 0;
                default:
                    break;
            }
        } catch (const std::exception& Error) {
            std::cout << "  Error: " << Error.what() << "\n";
        }
    }
}
