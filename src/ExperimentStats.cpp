// ExperimentStats.cpp

#include "ExperimentStats.h"
#include <cmath>

namespace bloom {

void ExperimentStats::Recordresult(bool Actualmembership, bool Predictedmembership) {
    if (Actualmembership && Predictedmembership) {
        ++Truepositive;
    } else if (!Actualmembership && !Predictedmembership) {
        ++Truenegative;
    } else if (!Actualmembership && Predictedmembership) {
        ++Falsepositive;
    } else {
        ++Falsenegative; // Must stay 0 for a correct Bloom filter
    }
}

void ExperimentStats::Reset() {
    Truepositive = 0;
    Truenegative = 0;
    Falsepositive = 0;
    Falsenegative = 0;
}

std::size_t ExperimentStats::Gettruepositive() const {
    return Truepositive;
}

std::size_t ExperimentStats::Gettruenegative() const {
    return Truenegative;
}

std::size_t ExperimentStats::Getfalsepositive() const {
    return Falsepositive;
}

std::size_t ExperimentStats::Getfalsenegative() const {
    return Falsenegative;
}

std::size_t ExperimentStats::Gettotalqueries() const {
    return Truepositive + Truenegative + Falsepositive + Falsenegative;
}

std::size_t ExperimentStats::Getmemberqueries() const {
    return Truepositive + Falsenegative;
}

std::size_t ExperimentStats::Getnonmemberqueries() const {
    return Falsepositive + Truenegative;
}

std::optional<double> ExperimentStats::Getfalsepositiverate() const {
    const std::size_t Denominator = Falsepositive + Truenegative;
    if (Denominator == 0) {
        return std::nullopt; // No non-members queried: rate is undefined, not 0%
    }
    return static_cast<double>(Falsepositive) / static_cast<double>(Denominator);
}

std::optional<double> ExperimentStats::Getfalsenegativerate() const {
    const std::size_t Denominator = Falsenegative + Truepositive;
    if (Denominator == 0) {
        return std::nullopt; // No members queried
    }
    return static_cast<double>(Falsenegative) / static_cast<double>(Denominator);
}

// Time: O(total query length + q * k) for q queries.
ExperimentStats Evaluatemembership(const BloomFilter& Filter, const Dataset& Data) {
    ExperimentStats Stats;
    for (const std::string& Word : Data.Members) {
        Stats.Recordresult(true, Filter.Mightcontain(Word));
    }
    for (const std::string& Word : Data.Nonmembers) {
        Stats.Recordresult(false, Filter.Mightcontain(Word));
    }
    return Stats;
}

double Theoreticalfalsepositiverate(std::size_t m, std::size_t k, std::size_t n) {
    const double Exponent = -static_cast<double>(k) * static_cast<double>(n) / static_cast<double>(m);
    return std::pow(1.0 - std::exp(Exponent), static_cast<double>(k));
}

}
