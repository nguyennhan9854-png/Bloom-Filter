// hash_diagnostic.cpp
// Week 1.1 diagnostic, NOT the official Week 2 benchmark.
// Reproduces the FNV-1a/DJB2 lowest-bit correlation and its effect on FPR for even and prime m.
// Data: DataGenerator(seed 42, lengths 5..10), 50,000 members, 50,000 non-members. No timing.

#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "BloomFilter.h"
#include "DataGenerator.h"
#include "HashFunctions.h"

using namespace bloom;

namespace {

struct Config {
    std::size_t m;
    std::size_t k;
};

// Theoretical FPR: finite-m form (1 - 1/m) and exp form; both are approximations.
double Theoryfinitem(double m, double k, double n) {
    return std::pow(1.0 - std::pow(1.0 - 1.0 / m, k * n), k);
}

double Theoryexp(double m, double k, double n) {
    return std::pow(1.0 - std::exp(-k * n / m), k);
}

void Rungroup(const std::string& Title, BaseHasher Hashfn,
              const std::vector<Config>& Configs, const Dataset& Data) {
    const double n = static_cast<double>(Data.Members.size());
    std::cout << "\n" << Title << "\n";
    for (const Config& c : Configs) {
        BloomFilter Filter(c.m, c.k, Hashfn);
        for (const auto& w : Data.Members) {
            Filter.Add(w);
        }
        std::size_t Falsenegatives = 0;
        for (const auto& w : Data.Members) {
            Falsenegatives += Filter.Mightcontain(w) ? 0 : 1;
        }
        std::size_t Falsepositives = 0;
        for (const auto& w : Data.Nonmembers) {
            Falsepositives += Filter.Mightcontain(w) ? 1 : 0;
        }
        const double Observed = 100.0 * static_cast<double>(Falsepositives) /
                                static_cast<double>(Data.Nonmembers.size());
        std::cout << std::fixed << std::setprecision(3)
                  << "  m=" << c.m << " k=" << c.k
                  << " | theory(1-1/m form)=" << 100.0 * Theoryfinitem(c.m, c.k, n) << "%"
                  << " theory(exp form)=" << 100.0 * Theoryexp(c.m, c.k, n) << "%"
                  << " | observed=" << Observed << "% (" << Falsepositives << "/"
                  << Data.Nonmembers.size() << ")"
                  << " | false negatives=" << Falsenegatives
                  << " | fill=" << std::setprecision(4) << Filter.Getfillratio() << "\n";
    }
}

void Parityreport(const std::string& Name, BaseHasher Hashfn,
                  const std::vector<std::string>& Words) {
    std::size_t Samebit0 = 0, Samebit1 = 0;
    for (const auto& w : Words) {
        const BaseHashes h = Hashfn(w);
        Samebit0 += ((h.H1 & 1ULL) == (h.H2 & 1ULL)) ? 1 : 0;
        Samebit1 += (((h.H1 >> 1) & 1ULL) == ((h.H2 >> 1) & 1ULL)) ? 1 : 0;
    }
    std::cout << "  " << Name << ": lowest bit equal for " << Samebit0 << " of "
              << Words.size() << " words; second-lowest bit equal for " << Samebit1
              << " of " << Words.size() << "\n";
}

// With even m, the correlation forces many items onto even positions only.
void Evenindexreport(const Dataset& Data, std::size_t m, std::size_t k) {
    BloomFilter Filter(m, k, HashStrategy::STANDARD); // This report is about the Standard baseline
    std::size_t Alleven = 0, Allsameparityasstart = 0;
    for (const auto& w : Data.Members) {
        const std::vector<std::size_t> Idx = Filter.Gethashindices(w);
        bool Even = true, Same = true;
        for (std::size_t v : Idx) {
            Even = Even && (v % 2 == 0);
            Same = Same && (v % 2 == Idx[0] % 2);
        }
        Alleven += Even ? 1 : 0;
        Allsameparityasstart += Same ? 1 : 0;
    }
    std::cout << "  baseline, m=" << m << ", k=" << k << ": " << Alleven << " of "
              << Data.Members.size() << " members use ONLY even indices; "
              << Allsameparityasstart << " use indices of a single parity\n";
}

}

int main() {
    std::cout << "WEEK 1.1 HASH DIAGNOSTIC (not the official Week 2 benchmark)\n";
    std::cout << "Data: DataGenerator(seed=42, length 5..10), 50000 members, 50000 non-members\n";
    const Dataset Data = DataGenerator(42).Generate(50000, 50000);
    std::cout << "Dataset valid (distinct, zero overlap): "
              << (DataGenerator::Isvaliddataset(Data) ? "yes" : "NO") << "\n";
    std::cout << "\nPARITY OF BASE HASHES (members)\n";
    Parityreport("baseline (FNV-1a, DJB2)", &Productionbasehashes, Data.Members);
    Parityreport("mixed (mix64 of both) ", &Mixedbasehashes, Data.Members);
    std::cout << "\nINDEX PARITY WITH EVEN m\n";
    Evenindexreport(Data, 500000, 7);
    const std::vector<Config> Evenconfigs = {{250000, 3}, {400000, 5}, {500000, 7}, {800000, 11}};
    const std::vector<Config> Primeconfigs = {{250007, 3}, {400009, 5}, {500009, 7}, {800011, 11}};
    Rungroup("BASELINE HASH, EVEN m", &Productionbasehashes, Evenconfigs, Data);
    Rungroup("BASELINE HASH, PRIME m", &Productionbasehashes, Primeconfigs, Data);
    Rungroup("MIXED HASH (experimental), EVEN m", &Mixedbasehashes, Evenconfigs, Data);
    Rungroup("MIXED HASH (experimental), PRIME m", &Mixedbasehashes, Primeconfigs, Data);
    std::cout << "\nNote: one run, one seed. Differences of a few hundredths of a percent\n"
                 "are within normal sampling noise for 50,000 queries.\n";
    return 0;
}
