// RealDataset.h
// Week 3: reads a real word list from a file, cleans it and splits it into
// members and non-members with a fixed seed. The result is a normal Dataset,
// so Runexperiment() works on real data exactly as on generated data.

#ifndef BLOOM_REAL_DATASET_H
#define BLOOM_REAL_DATASET_H

#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>
#include <vector>
#include "DataGenerator.h"

namespace bloom {

// What happened to the lines of the input file.
struct WordlistStats {
    std::size_t Linesread = 0;      // Every line, empty ones included
    std::size_t Emptylines = 0;     // Empty after trimming
    std::size_t Invalidlines = 0;   // Not 1..64 letters a-z after cleaning
    std::size_t Duplicatelines = 0; // Same word seen before (after cleaning)
    std::size_t Crlines = 0;        // Kept lines that ended with '\r' (Windows line ends)
    std::size_t Normalizedlines = 0; // Kept lines changed by trimming or lower-casing
    std::size_t Keptwords = 0;
};

// Removes '\r', trims spaces and tabs at both ends and turns ASCII A-Z into a-z.
std::string Normalizeword(const std::string& Line);

// True for 1..64 characters, all in a-z.
bool Isvalidword(const std::string& Word);

// Reads one word per line. Keeps the first copy of each valid word, in file order.
std::vector<std::string> Parsewordlist(std::istream& In, WordlistStats& Stats);

// Throws std::runtime_error if the file cannot be opened and
// std::invalid_argument if it has no valid word.
std::vector<std::string> Loadwordlist(const std::string& Path, WordlistStats& Stats);

// Shuffles a copy of the distinct words with mt19937_64(Seed) (Fisher-Yates, plain %),
// then takes the first Membercount words as members and the next Nonmembercount as
// non-members. Throws std::invalid_argument for a zero count or too few words.
Dataset Splitwords(const std::vector<std::string>& Words, std::size_t Membercount,
                   std::size_t Nonmembercount, std::uint64_t Seed);

}

#endif  // BLOOM_REAL_DATASET_H
