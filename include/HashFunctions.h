// HashFunctions.h
// Two base hashes (h1, h2) per item; BloomFilter derives k positions by double hashing.

#ifndef BLOOM_HASH_FUNCTIONS_H
#define BLOOM_HASH_FUNCTIONS_H

#include <cstdint>
#include <string>

namespace bloom {

struct BaseHashes {
    std::uint64_t H1;
    std::uint64_t H2;
};

// Function pointer lets the filter switch hash strategy (baseline, mixed, toy).
using BaseHasher = BaseHashes (*)(const std::string&);

// FNV-1a 64-bit (Fowler-Noll-Vo): XOR each byte, then multiply by the FNV prime.
std::uint64_t Fnv1a64(const std::string& Text);

// DJB2 (Daniel J. Bernstein) in 64 bits: hash = hash * 33 + byte, starting at 5381.
std::uint64_t Djb2_64(const std::string& Text);

// Standard strategy, the documented baseline (default in Weeks 1 and 2): h1 = FNV-1a, h2 = DJB2.
// Known correlation: the lowest bits of h1 and h2 are always equal,
// which skews positions when m is even (see docs/Hash_Quality_Review.md).
BaseHashes Productionbasehashes(const std::string& Text);

// MurmurHash3 fmix64 finalizer (Austin Appleby, public domain); a bijection on 64-bit values.
std::uint64_t Mix64(std::uint64_t Value);

// Mixed strategy, the default since Week 3: Mix64 applied to both baseline hashes.
BaseHashes Mixedbasehashes(const std::string& Text);

// Simple hashes for manual hand-trace verification only; poor distribution.
// h1 = sum of byte values, h2 = 1 + (first byte mod 7), or 1 for an empty string.
BaseHashes Toybasehashes(const std::string& Text);
// Hash strategies selectable in the console. CUSTOM marks a user-supplied hash function.
enum class HashStrategy {
    STANDARD,
    MIXED,
    TOY,
    CUSTOM
};
// Default strategy since Week 3, chosen from the Week 2 and Week 3 results
// (docs/week3/Hash_Strategy_Decision.md). Standard stays available as the baseline.
constexpr HashStrategy DEFAULT_HASH_STRATEGY = HashStrategy::MIXED;
// Throws std::invalid_argument for CUSTOM (it has no built-in function).
BaseHasher Gethasher(HashStrategy Strategy);
std::string Getstrategyname(HashStrategy Strategy);

}

#endif  // BLOOM_HASH_FUNCTIONS_H
