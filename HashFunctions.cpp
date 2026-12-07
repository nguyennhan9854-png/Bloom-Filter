// HashFunctions.cpp

#include "HashFunctions.h"
#include <stdexcept>

namespace bloom {

// Time: O(L).
std::uint64_t Fnv1a64(const std::string& Text) {
    const std::uint64_t OFFSET_BASIS = 14695981039346656037ULL; // FNV-1a 64-bit constants
    const std::uint64_t PRIME = 1099511628211ULL;
    std::uint64_t Hash = OFFSET_BASIS;
    for (unsigned char Byte : Text) { // Bytes above 127 stay positive
        Hash ^= Byte;
        Hash *= PRIME; // Intentional unsigned overflow (mod 2^64)
    }
    return Hash;
}

// Time: O(L).
std::uint64_t Djb2_64(const std::string& Text) {
    std::uint64_t Hash = 5381ULL;
    for (unsigned char Byte : Text) {
        Hash = Hash * 33ULL + Byte; // Intentional unsigned overflow
    }
    return Hash;
}

BaseHashes Productionbasehashes(const std::string& Text) {
    return BaseHashes{Fnv1a64(Text), Djb2_64(Text)};
}

// Mix the hash bits to improve distribution (MurmurHash3 fmix64 constants).
std::uint64_t Mix64(std::uint64_t Value) {
    Value ^= Value >> 33;
    Value *= 0xff51afd7ed558ccdULL;
    Value ^= Value >> 33;
    Value *= 0xc4ceb9fe1a85ec53ULL;
    Value ^= Value >> 33;
    return Value;
}

BaseHashes Mixedbasehashes(const std::string& Text) {
    return BaseHashes{Mix64(Fnv1a64(Text)), Mix64(Djb2_64(Text))};
}

BaseHashes Toybasehashes(const std::string& Text) {
    std::uint64_t Sum = 0;
    for (unsigned char Byte : Text) {
        Sum += Byte;
    }
    std::uint64_t Step = 1;
    if (!Text.empty()) {
        Step = 1 + static_cast<unsigned char>(Text[0]) % 7;
    }
    return BaseHashes{Sum, Step};
}

BaseHasher Gethasher(HashStrategy Strategy) {
    switch (Strategy) {
        case HashStrategy::STANDARD:
            return &Productionbasehashes;
        case HashStrategy::MIXED:
            return &Mixedbasehashes;
        case HashStrategy::TOY:
            return &Toybasehashes;
        default:
            throw std::invalid_argument("CUSTOM strategy has no built-in hash function.");
    }
}

std::string Getstrategyname(HashStrategy Strategy) {
    switch (Strategy) {
        case HashStrategy::STANDARD:
            return "Standard (FNV-1a + DJB2)";
        case HashStrategy::MIXED:
            return "Mixed (fmix64 of FNV-1a and DJB2)";
        case HashStrategy::TOY:
            return "Toy (hand-trace only)";
        default:
            return "Custom";
    }
}

}
