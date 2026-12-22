// BloomFilter.h
// Standard Bloom filter for strings: m bits, k positions per item (double hashing).
// Positive answer = possibly present; negative answer is always correct (no false negatives).

#ifndef BLOOM_BLOOM_FILTER_H
#define BLOOM_BLOOM_FILTER_H

#include <cstddef>
#include <string>
#include <vector>
#include "HashFunctions.h"

namespace bloom {

// Result of one membership query with its probe count.
struct QueryResult {
    bool Possiblypresent = false;
    std::size_t Checkedbits = 0; // Probes made, not distinct bits (positions may repeat)
};

class BloomFilter {
public:
    static constexpr std::size_t MAX_DISPLAY_BITS = 128; // Larger arrays are not printed
    // Throws std::invalid_argument for m == 0, k == 0, m > SIZE_MAX / 2 or a null hash function.
    // Without a hash function the default strategy is used (Mixed since Week 3).
    BloomFilter(std::size_t m, std::size_t k,
                BaseHasher Hashfn = Gethasher(DEFAULT_HASH_STRATEGY));
    // Throws std::invalid_argument for HashStrategy::CUSTOM.
    BloomFilter(std::size_t m, std::size_t k, HashStrategy Selectedstrategy);
    void Add(const std::string& Item);
    bool Mightcontain(const std::string& Item) const;
    QueryResult Inspectquery(const std::string& Item) const;
    // Required API names from the project statement.
    void add(const std::string& Item);
    bool might_contain(const std::string& Item) const;
    void Clear(); // Keeps m, k and the hash strategy
    // Read-only inspection; no access to modify the bits.
    std::size_t Getbitarraysize() const;
    std::size_t Gethashcount() const;
    std::size_t Getsetbitcount() const;
    double Getfillratio() const;
    std::size_t Getstoragebytes() const; // Bytes reserved by the packed bit array
    std::size_t Getinsertcount() const; // Number of Add() calls, not distinct items
    HashStrategy Gethashstrategy() const;
    bool Getbit(std::size_t Index) const; // Throws std::out_of_range
    BaseHashes Getbasehashes(const std::string& Item) const;
    // Debug and display helper; allocates O(k), so queries do not use it.
    std::vector<std::size_t> Gethashindices(const std::string& Item) const;
    // Bit 0 first. Throws std::length_error if m > MAX_DISPLAY_BITS.
    std::string Getbitarraystring() const;
private:
    // Start and step of the double-hashing sequence, shared by all operations.
    struct ProbeSequence {
        std::size_t Start;
        std::size_t Step;
    };
    ProbeSequence Makeprobesequence(const std::string& Item) const;
    std::size_t Bitcount;  // m
    std::size_t Hashcount; // k
    BaseHasher Hasher;
    HashStrategy Strategy;
    std::vector<bool> Bits; // Packed bit array
    std::size_t Setbitcount;
    std::size_t Insertcount;
};

}

#endif  // BLOOM_BLOOM_FILTER_H
