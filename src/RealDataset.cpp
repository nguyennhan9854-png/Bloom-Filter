// RealDataset.cpp

#include "RealDataset.h"
#include <fstream>
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <utility>

namespace bloom {

std::string Normalizeword(const std::string& Line) {
    std::size_t Begin = 0;
    std::size_t End = Line.size();
    while (Begin < End && (Line[Begin] == ' ' || Line[Begin] == '\t' || Line[Begin] == '\r')) {
        ++Begin;
    }
    while (End > Begin && (Line[End - 1] == ' ' || Line[End - 1] == '\t' || Line[End - 1] == '\r')) {
        --End;
    }
    std::string Word = Line.substr(Begin, End - Begin);
    for (char& Letter : Word) {
        if (Letter >= 'A' && Letter <= 'Z') {
            Letter = static_cast<char>(Letter - 'A' + 'a'); // ASCII only, no locale
        }
    }
    return Word;
}

bool Isvalidword(const std::string& Word) {
    if (Word.empty() || Word.size() > DataGenerator::MAX_WORD_LENGTH) {
        return false;
    }
    for (char Letter : Word) {
        if (Letter < 'a' || Letter > 'z') {
            return false;
        }
    }
    return true;
}

std::vector<std::string> Parsewordlist(std::istream& In, WordlistStats& Stats) {
    Stats = WordlistStats();
    std::vector<std::string> Words;
    std::unordered_set<std::string> Seen;
    std::string Line;
    while (std::getline(In, Line)) {
        ++Stats.Linesread;
        const std::string Word = Normalizeword(Line);
        if (Word.empty()) {
            ++Stats.Emptylines;
            continue;
        }
        if (!Isvalidword(Word)) {
            ++Stats.Invalidlines;
            continue;
        }
        if (!Seen.insert(Word).second) {
            ++Stats.Duplicatelines;
            continue;
        }
        const bool Hascr = !Line.empty() && Line.back() == '\r';
        if (Hascr) {
            ++Stats.Crlines;
        }
        if (Word != Line.substr(0, Line.size() - (Hascr ? 1 : 0))) {
            ++Stats.Normalizedlines;
        }
        Words.push_back(Word);
    }
    Stats.Keptwords = Words.size();
    return Words;
}

std::vector<std::string> Loadwordlist(const std::string& Path, WordlistStats& Stats) {
    std::ifstream In(Path, std::ios::binary); // Binary: the same bytes on Windows and Linux
    if (!In) {
        throw std::runtime_error("cannot open word list: " + Path);
    }
    std::vector<std::string> Words = Parsewordlist(In, Stats);
    if (Words.empty()) {
        throw std::invalid_argument("word list has no valid word: " + Path);
    }
    return Words;
}

Dataset Splitwords(const std::vector<std::string>& Words, std::size_t Membercount,
                   std::size_t Nonmembercount, std::uint64_t Seed) {
    if (Membercount == 0 || Nonmembercount == 0) {
        throw std::invalid_argument("member and non-member counts must be positive");
    }
    if (Membercount > Words.size() || Nonmembercount > Words.size() - Membercount) {
        throw std::invalid_argument("not enough words for the requested split");
    }
    std::vector<std::string> All = Words;
    // Same Fisher-Yates as DataGenerator: only Rng() and %, so it is portable.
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

}
