// ExperimentStats.h
// Confusion counts (TP, TN, FP, FN) for membership queries with known ground truth.

#ifndef BLOOM_EXPERIMENT_STATS_H
#define BLOOM_EXPERIMENT_STATS_H

#include <cstddef>
#include <optional>
#include "BloomFilter.h"
#include "DataGenerator.h"

namespace bloom {

class ExperimentStats {
public:
    // Actualmembership comes from the known dataset, never from the filter itself.
    void Recordresult(bool Actualmembership, bool Predictedmembership);
    void Reset();
    std::size_t Gettruepositive() const;
    std::size_t Gettruenegative() const;
    std::size_t Getfalsepositive() const;
    std::size_t Getfalsenegative() const;
    std::size_t Gettotalqueries() const;
    std::size_t Getmemberqueries() const;    // TP + FN
    std::size_t Getnonmemberqueries() const; // FP + TN
    // FPR = FP / (FP + TN); empty when there were no non-member queries.
    std::optional<double> Getfalsepositiverate() const;
    // FNR = FN / (FN + TP); empty when there were no member queries.
    std::optional<double> Getfalsenegativerate() const;
private:
    std::size_t Truepositive = 0;
    std::size_t Truenegative = 0;
    std::size_t Falsepositive = 0;
    std::size_t Falsenegative = 0;
};

// Queries every member (actual = true) and non-member (actual = false).
// The filter is read only; insert the members before calling this.
ExperimentStats Evaluatemembership(const BloomFilter& Filter, const Dataset& Data);

// FPR ~= (1 - e^(-k n / m))^k for n distinct inserted items; an approximation.
double Theoreticalfalsepositiverate(std::size_t m, std::size_t k, std::size_t n);

}

#endif  // BLOOM_EXPERIMENT_STATS_H
