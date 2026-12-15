// BloomFilter.cpp

#include "BloomFilter.h"
#include <limits>
#include <stdexcept>

namespace bloom {

namespace {
// Index + Step must not overflow size_t; both stay below m.
constexpr std::size_t MAX_BIT_COUNT = std::numeric_limits<std::size_t>::max() / 2;

HashStrategy Strategyof(BaseHasher Hashfn) {
    if (Hashfn == &Productionbasehashes) {
        return HashStrategy::STANDARD;
    }
    if (Hashfn == &Mixedbasehashes) {
        return HashStrategy::MIXED;
    }
    if (Hashfn == &Toybasehashes) {
        return HashStrategy::TOY;
    }
    return HashStrategy::CUSTOM;
}
}

BloomFilter::BloomFilter(std::size_t m, std::size_t k, BaseHasher Hashfn)
    : Bitcount(m),
      Hashcount(k),
      Hasher(Hashfn),
      Strategy(Strategyof(Hashfn)),
      Bits(),
      Setbitcount(0),
      Insertcount(0) {
    if (m == 0) {
        throw std::invalid_argument("Bit array size m must be greater than 0.");
    }
    if (k == 0) {
        throw std::invalid_argument("Number of hash functions k must be greater than 0.");
    }
    if (m > MAX_BIT_COUNT) {
        throw std::invalid_argument("Bit array size m is too large.");
    }
    if (Hashfn == nullptr) {
        throw std::invalid_argument("Hash function must not be null.");
    }
    Bits.assign(m, false); // Allocate only after validation
}

BloomFilter::BloomFilter(std::size_t m, std::size_t k, HashStrategy Selectedstrategy)
    : BloomFilter(m, k, Gethasher(Selectedstrategy)) {
}

BaseHashes BloomFilter::Getbasehashes(const std::string& Item) const {
    return Hasher(Item);
}

// Double hashing: index(i) = (Start + i * Step) mod m, one hash call per item.
// Period is m / gcd(Step, m); a prime m keeps the k positions distinct while k <= m.
BloomFilter::ProbeSequence BloomFilter::Makeprobesequence(const std::string& Item) const {
    const BaseHashes Base = Hasher(Item);
    ProbeSequence Sequence;
    Sequence.Start = static_cast<std::size_t>(Base.H1 % Bitcount);
    Sequence.Step = static_cast<std::size_t>(Base.H2 % Bitcount);
    // Zero-step fix; the result then differs from (h1 + i * h2) mod m.
    if (Sequence.Step == 0) {
        Sequence.Step = 1;
    }
    return Sequence;
}

// Time: O(L + k), space: O(k).
std::vector<std::size_t> BloomFilter::Gethashindices(const std::string& Item) const {
    const ProbeSequence Sequence = Makeprobesequence(Item);
    std::vector<std::size_t> Indices;
    Indices.reserve(Hashcount);
    std::size_t Index = Sequence.Start;
    for (std::size_t i = 0; i < Hashcount; ++i) {
        Indices.push_back(Index);
        Index = (Index + Sequence.Step) % Bitcount;
    }
    return Indices;
}

// Time: O(L + k), auxiliary space: O(1).
void BloomFilter::Add(const std::string& Item) {
    const ProbeSequence Sequence = Makeprobesequence(Item);
    std::size_t Index = Sequence.Start;
    for (std::size_t i = 0; i < Hashcount; ++i) {
        if (!Bits[Index]) {
            Bits[Index] = true;
            ++Setbitcount; // Count newly set bits only; an already set bit is not counted again
        }
        Index = (Index + Sequence.Step) % Bitcount; // Next position, no i * Step overflow
    }
    ++Insertcount; // Counts calls, so a repeated item is counted again
}

// Membership query with probe counting.
// Best case: O(L + 1), worst case: O(L + k), auxiliary space: O(1).
QueryResult BloomFilter::Inspectquery(const std::string& Item) const {
    const ProbeSequence Sequence = Makeprobesequence(Item);
    QueryResult Result;
    std::size_t Index = Sequence.Start;
    for (std::size_t i = 0; i < Hashcount; ++i) {
        ++Result.Checkedbits; // Count the probe before reading the bit
        if (!Bits[Index]) {
            return Result; // Early exit: zero bit means absent
        }
        Index = (Index + Sequence.Step) % Bitcount;
    }
    Result.Possiblypresent = true; // All k bits are 1: may still be a false positive
    return Result;
}

// Same algorithm as Inspectquery(); only the membership answer is returned.
bool BloomFilter::Mightcontain(const std::string& Item) const {
    return Inspectquery(Item).Possiblypresent;
}

void BloomFilter::add(const std::string& Item) {
    Add(Item);
}

bool BloomFilter::might_contain(const std::string& Item) const {
    return Mightcontain(Item);
}

void BloomFilter::Clear() {
    Bits.assign(Bitcount, false);
    Setbitcount = 0;
    Insertcount = 0;
}

std::size_t BloomFilter::Getbitarraysize() const {
    return Bitcount;
}

std::size_t BloomFilter::Gethashcount() const {
    return Hashcount;
}

std::size_t BloomFilter::Getsetbitcount() const {
    return Setbitcount;
}

double BloomFilter::Getfillratio() const {
    return static_cast<double>(Setbitcount) / static_cast<double>(Bitcount);
}

// std::vector<bool> packs bits into machine words, so this is ceil(m / word bits) words.
std::size_t BloomFilter::Getstoragebytes() const {
    return (Bits.capacity() + 7) / 8;
}

std::size_t BloomFilter::Getinsertcount() const {
    return Insertcount;
}

HashStrategy BloomFilter::Gethashstrategy() const {
    return Strategy;
}

bool BloomFilter::Getbit(std::size_t Index) const {
    if (Index >= Bitcount) {
        throw std::out_of_range("Bit index is outside the bit array.");
    }
    return Bits[Index];
}

std::string BloomFilter::Getbitarraystring() const {
    if (Bitcount > MAX_DISPLAY_BITS) {
        throw std::length_error("Bit array is too large to display.");
    }
    std::string Result;
    Result.reserve(Bitcount);
    for (std::size_t i = 0; i < Bitcount; ++i) {
        Result.push_back(Bits[i] ? '1' : '0');
    }
    return Result;
}

}
