// DataGenerator.h
// Reproducible lowercase word sets: distinct members and disjoint non-members.
// Practical limits are documented in docs/Week1_Review.md.

#ifndef BLOOM_DATA_GENERATOR_H
#define BLOOM_DATA_GENERATOR_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace bloom {

struct Dataset {
    std::vector<std::string> Members;
    std::vector<std::string> Nonmembers;
};

class DataGenerator {
public:
    static constexpr std::size_t MAX_WORD_LENGTH = 64;
    static constexpr std::size_t MAX_TOTAL_WORDS = 10000000; // Memory limit per call
    static constexpr std::size_t MAX_ENUMERATED_WORDS = 2000000; // Limit for dense requests
    // Throws std::invalid_argument unless 1 <= Minimumlength <= Maximumlength <= 64.
    DataGenerator(std::uint64_t Seedvalue, std::size_t Minimumlength = 5,
                  std::size_t Maximumlength = 10);
    // Same seed gives the same data. Throws std::invalid_argument for impossible,
    // overflowing or over-limit requests.
    Dataset Generate(std::size_t Membercount, std::size_t Nonmembercount) const;
    // Saturates instead of overflowing for long word lengths.
    std::uint64_t Possiblewordcount() const;
    // True if both lists are duplicate-free and disjoint.
    static bool Isvaliddataset(const Dataset& Data);
private:
    Dataset Generaterandom(std::size_t Membercount, std::size_t Nonmembercount,
                           bool& Succeeded) const;
    Dataset Generatebyenumeration(std::size_t Membercount,
                                  std::size_t Nonmembercount) const;
    std::uint64_t Seed;
    std::size_t Minlength;
    std::size_t Maxlength;
};

}

#endif  // BLOOM_DATA_GENERATOR_H
