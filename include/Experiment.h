// Experiment.h
// Week 2 large-scale experiments: one (m, k, hash strategy) run on a fixed dataset,
// with confusion counts, theory, probe counts, timing and memory.

#ifndef BLOOM_EXPERIMENT_H
#define BLOOM_EXPERIMENT_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "BloomFilter.h"
#include "DataGenerator.h"
#include "HashFunctions.h"

namespace bloom {

struct ExperimentConfig {
    std::string Id;
    std::size_t m = 0;
    std::size_t k = 0;
    HashStrategy Strategy = HashStrategy::STANDARD;
};

struct Interval {
    double Low = 0.0;
    double High = 0.0;
};

struct ExperimentResult {
    ExperimentConfig Config;
    std::uint64_t Seed = 0;
    std::size_t Membercount = 0; // n, distinct items inserted
    std::size_t Nonmembercount = 0;
    std::size_t Truepositive = 0;
    std::size_t Truenegative = 0;
    std::size_t Falsepositive = 0;
    std::size_t Falsenegative = 0;
    double Accuracy = 0.0;
    double Fpr = 0.0;          // FP / (FP + TN)
    double Fnr = 0.0;          // FN / (FN + TP)
    double Theoryfpr = 0.0;    // (1 - e^(-kn/m))^k
    double Fprgap = 0.0;       // Fpr - Theoryfpr, signed, as a fraction (x100 = percentage points)
    Interval Fprci;            // Wilson 95% interval for the FPR
    double Optimalk = 0.0;     // (m / n) ln 2
    std::size_t Setbits = 0;
    double Fillratio = 0.0;
    double Expectedfill = 0.0; // 1 - e^(-kn/m)
    std::size_t Theorybytes = 0;  // ceil(m / 8)
    std::size_t Storagebytes = 0; // Bytes reserved by std::vector<bool>
    double Insertms = 0.0;     // Median over the timing repeats
    double Queryms = 0.0;
    double Totalms = 0.0;
    std::size_t Memberprobes = 0;
    std::size_t Nonmemberprobes = 0;
    std::size_t Actualprobes = 0;
    std::size_t Maxprobes = 0; // Queries * k, the cost without early exit
    std::size_t Savedprobes = 0;
    double Savedratio = 0.0;
};

// How the k positions of the inserted items are spread (hash quality check).
struct PositionStats {
    std::size_t Totalhits = 0;      // n * k positions
    std::size_t Evenhits = 0;       // Positions with an even index
    double Expectedevenshare = 0.0; // Share of even indices in 0..m-1
    std::size_t Allevenitems = 0;   // Items whose k positions are all even
    std::size_t Repeatedpositions = 0; // Positions that repeat inside one item
};

// The eight Week 2 settings E01-E08 with n = 50,000 in mind.
std::vector<ExperimentConfig> Week2suite(HashStrategy Strategy);

// Inserts all members into a new filter, queries every member and non-member.
// Counts come from the first run; times are the median of Timingrepeats runs.
// Throws std::invalid_argument for an empty member or non-member list or Timingrepeats == 0.
ExperimentResult Runexperiment(const ExperimentConfig& Config, const Dataset& Data,
                               std::uint64_t Seed, std::size_t Timingrepeats = 1);

PositionStats Analyzepositions(const BloomFilter& Filter, const std::vector<std::string>& Items);

// Wilson score interval; z = 1.96 gives about 95%.
Interval Wilsoninterval(std::size_t Successes, std::size_t Trials, double z = 1.96);

double Optimalhashcount(std::size_t m, std::size_t n);

bool Isprime(std::size_t Value);

// FNV-1a over all words in order, to check that two runs used the same dataset.
std::uint64_t Datasetdigest(const Dataset& Data);

std::string Resultcsvheader();
std::string Resultcsvrow(const ExperimentResult& Result);

}

#endif  // BLOOM_EXPERIMENT_H
