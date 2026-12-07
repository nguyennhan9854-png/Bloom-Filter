// DataGenerator.cpp

#include "DataGenerator.h"
#include <limits>
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <utility>

namespace bloom {

namespace {

// Saturation ceiling for the capacity count; far above any real request.
constexpr std::uint64_t SATURATION = std::numeric_limits<std::uint64_t>::max() / 2;

std::uint64_t Saturatingadd(std::uint64_t a, std::uint64_t b) {
    return (a > SATURATION - b) ? SATURATION : a + b;
}

std::uint64_t Saturatingmul(std::uint64_t a, std::uint64_t b) {
    if (a != 0 && b > SATURATION / a) {
        return SATURATION;
    }
    return a * b;
}

}

DataGenerator::DataGenerator(std::uint64_t Seedvalue, std::size_t Minimumlength,
                             std::size_t Maximumlength)
    : Seed(Seedvalue), Minlength(Minimumlength), Maxlength(Maximumlength) {
    if (Minimumlength == 0 || Minimumlength > Maximumlength) {
        throw std::invalid_argument("Need 1 <= minLength <= maxLength.");
    }
    if (Maximumlength > MAX_WORD_LENGTH) {
        throw std::invalid_argument("maxLength is larger than the supported limit (64).");
    }
}

// Sum of 26^Len over all allowed lengths, with saturating arithmetic.
std::uint64_t DataGenerator::Possiblewordcount() const {
    std::uint64_t Total = 0;
    for (std::size_t Len = Minlength; Len <= Maxlength; ++Len) {
        std::uint64_t Count = 1;
        for (std::size_t i = 0; i < Len; ++i) {
            Count = Saturatingmul(Count, 26);
        }
        Total = Saturatingadd(Total, Count);
    }
    return Total;
}

Dataset DataGenerator::Generate(std::size_t Membercount,
                                std::size_t Nonmembercount) const {
    // Prevent overflow in Membercount + Nonmembercount.
    if (Membercount > std::numeric_limits<std::size_t>::max() - Nonmembercount) {
        throw std::invalid_argument("memberCount + nonMemberCount overflows.");
    }
    const std::size_t Needed = Membercount + Nonmembercount;
    if (Needed == 0) {
        return Dataset{};
    }
    if (Needed > MAX_TOTAL_WORDS) {
        throw std::invalid_argument("Request exceeds the practical limit of 10 million words.");
    }
    // Capacity validation: reject only truly impossible requests.
    const std::uint64_t Capacity = Possiblewordcount();
    if (static_cast<std::uint64_t>(Needed) > Capacity) {
        throw std::invalid_argument("Not enough distinct words exist for these lengths.");
    }
    // Sparse request: random generation, same sequence as Week 1 for the same seed.
    if (static_cast<std::uint64_t>(Needed) <= Capacity / 2) {
        bool Succeeded = false;
        Dataset Data = Generaterandom(Membercount, Nonmembercount, Succeeded);
        if (Succeeded) {
            return Data;
        }
        // Retry limit reached (very unlikely): fall back to enumeration if small enough.
    }
    // Dense request: enumerate all words, then shuffle.
    if (Capacity > MAX_ENUMERATED_WORDS) {
        throw std::invalid_argument(
            "Request is too dense for practical generation (more than 2 million possible words).");
    }
    return Generatebyenumeration(Membercount, Nonmembercount);
}

Dataset DataGenerator::Generaterandom(std::size_t Membercount,
                                      std::size_t Nonmembercount,
                                      bool& Succeeded) const {
    // Fixed seed for reproducible experiments. mt19937_64 is identical on all compilers;
    // uniform_int_distribution is not, so plain % is used (its small bias is acceptable).
    std::mt19937_64 Rng(Seed);
    const std::size_t Lengthrange = Maxlength - Minlength + 1;
    const std::size_t Needed = Membercount + Nonmembercount;
    // Bounded retries instead of an endless loop; generous for requests up to half the capacity.
    const std::uint64_t Maxattempts = 256ULL * Needed + 1024ULL;
    std::uint64_t Attempts = 0;
    std::unordered_set<std::string> Used;
    Used.reserve(Needed * 2);
    auto Makeword = [&]() {
        const std::size_t Len = Minlength + static_cast<std::size_t>(Rng() % Lengthrange);
        std::string Word(Len, 'a');
        for (std::size_t i = 0; i < Len; ++i) {
            Word[i] = static_cast<char>('a' + Rng() % 26);
        }
        return Word;
    };
    Dataset Data;
    Data.Members.reserve(Membercount);
    Data.Nonmembers.reserve(Nonmembercount);
    // One shared Used set keeps words unique and prevents member/non-member overlap.
    while (Data.Members.size() < Membercount) {
        if (++Attempts > Maxattempts) {
            Succeeded = false;
            return Dataset{};
        }
        std::string Word = Makeword();
        if (Used.insert(Word).second) {
            Data.Members.push_back(Word);
        }
    }
    while (Data.Nonmembers.size() < Nonmembercount) {
        if (++Attempts > Maxattempts) {
            Succeeded = false;
            return Dataset{};
        }
        std::string Word = Makeword();
        if (Used.insert(Word).second) {
            Data.Nonmembers.push_back(Word);
        }
    }
    Succeeded = true;
    return Data;
}

// Dense datasets: list every word, shuffle with the seed, split into two disjoint parts.
Dataset DataGenerator::Generatebyenumeration(std::size_t Membercount,
                                             std::size_t Nonmembercount) const {
    std::vector<std::string> All;
    All.reserve(static_cast<std::size_t>(Possiblewordcount()));
    for (std::size_t Len = Minlength; Len <= Maxlength; ++Len) {
        std::string Word(Len, 'a');
        while (true) {
            All.push_back(Word);
            // Odometer increment: "aaz" -> "aba".
            std::size_t Pos = Len;
            while (Pos > 0 && Word[Pos - 1] == 'z') {
                Word[Pos - 1] = 'a';
                --Pos;
            }
            if (Pos == 0) {
                break; // All words of this length listed
            }
            ++Word[Pos - 1];
        }
    }
    // Fisher-Yates shuffle; only Rng() and % are used, so it is portable.
    std::mt19937_64 Rng(Seed);
    for (std::size_t i = All.size(); i > 1; --i) {
        const std::size_t j = static_cast<std::size_t>(Rng() % i);
        std::swap(All[i - 1], All[j]);
    }
    Dataset Data;
    Data.Members.assign(All.begin(), All.begin() + static_cast<std::ptrdiff_t>(Membercount));
    Data.Nonmembers.assign(All.begin() + static_cast<std::ptrdiff_t>(Membercount),
                           All.begin() + static_cast<std::ptrdiff_t>(Membercount + Nonmembercount));
    return Data;
}

bool DataGenerator::Isvaliddataset(const Dataset& Data) {
    std::unordered_set<std::string> Memberset(Data.Members.begin(), Data.Members.end());
    if (Memberset.size() != Data.Members.size()) {
        return false; // Duplicate member
    }
    std::unordered_set<std::string> Nonmemberset;
    for (const std::string& Word : Data.Nonmembers) {
        if (Memberset.count(Word) != 0) {
            return false; // Overlap
        }
        if (!Nonmemberset.insert(Word).second) {
            return false; // Duplicate non-member
        }
    }
    return true;
}

}
