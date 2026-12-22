// test_bloom.cpp
// Automated tests, no external library. Exit code 1 if any test fails.
// T01-T30: Week 1 tests (inputs and expected results unchanged). T31-T41: Week 1.1 regressions.
// T42-T55: Week 1 Final (Query Trace, ExperimentStats, new hand trace, hash strategies).
// T56-T69: Week 2 (large-scale experiment, new hand traces D and E, Wilson interval, CSV).
// T-NHAN-01, T-LUAN-01: the students' own Week 2 tests.
// T70-T79: Week 3 (real word list loader, split, default hash strategy, real-data run).
// Expected hash values come from tools/independent_hashes.py and the published
// FNV-1a test vectors, not from this C++ code.

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "BloomFilter.h"
#include "DataGenerator.h"
#include "Experiment.h"
#include "ExperimentStats.h"
#include "HashFunctions.h"
#include "RealDataset.h"

using namespace bloom;

namespace {

struct Outcome {
    bool Passed;
    std::string Expected;
    std::string Actual;
};

struct TestCase {
    std::string Id;
    std::string Name;
    std::string Description;
    std::function<Outcome()> Run;
};

std::string Tostring(const std::vector<std::size_t>& Values) {
    std::ostringstream Out;
    Out << "[";
    for (std::size_t i = 0; i < Values.size(); ++i) {
        Out << (i > 0 ? ", " : "") << Values[i];
    }
    Out << "]";
    return Out.str();
}

std::string Booltext(bool Value) {
    return Value ? "true" : "false";
}

Outcome Check(bool Condition, const std::string& Expected, const std::string& Actual) {
    return Outcome{Condition, Expected, Actual};
}

#ifndef BLOOM_SOURCE_DIR
#define BLOOM_SOURCE_DIR "." // CMake sets the project folder; otherwise run from the project root
#endif

std::string Realwordfile() {
    return std::string(BLOOM_SOURCE_DIR) + "/data/real/words_alpha.txt";
}

// Writes Text byte for byte to a file in the temp folder and returns its path.
std::string Writetempfile(const std::string& Name, const std::string& Text) {
    const std::filesystem::path Path = std::filesystem::temp_directory_path() / Name;
    std::ofstream Out(Path, std::ios::binary);
    Out << Text;
    return Path.string();
}

std::string Joinwords(const std::vector<std::string>& Words) {
    std::string Text;
    for (std::size_t i = 0; i < Words.size(); ++i) {
        Text += (i > 0 ? "," : "") + Words[i];
    }
    return Text;
}

std::string Hextext(std::uint64_t Value) {
    std::ostringstream Out;
    Out << "0x" << std::hex << std::setw(16) << std::setfill('0') << Value;
    return Out.str();
}

// H2 is a multiple of 10, so Step = 0 for m = 10 (zero-step rule).
BaseHashes Zerostephasher(const std::string&) {
    return BaseHashes{3, 20};
}

std::vector<TestCase> Buildtests() {
    std::vector<TestCase> Tests;
    Tests.push_back({"T01", "Constructor stores m and k",
        "BloomFilter(100, 4) reports m = 100, k = 4, 0 set bits.",
        [] {
            BloomFilter f(100, 4);
            std::ostringstream Actual;
            Actual << "m=" << f.Getbitarraysize() << " k=" << f.Gethashcount()
                   << " set=" << f.Getsetbitcount();
            return Check(Actual.str() == "m=100 k=4 set=0", "m=100 k=4 set=0", Actual.str());
        }});
    Tests.push_back({"T02", "Invalid m = 0",
        "Constructor must throw std::invalid_argument when m = 0.",
        [] {
            try {
                BloomFilter f(0, 3);
                return Check(false, "invalid_argument thrown", "no exception");
            } catch (const std::invalid_argument&) {
                return Check(true, "invalid_argument thrown", "invalid_argument thrown");
            }
        }});
    Tests.push_back({"T03", "Invalid k = 0",
        "Constructor must throw std::invalid_argument when k = 0.",
        [] {
            try {
                BloomFilter f(10, 0);
                return Check(false, "invalid_argument thrown", "no exception");
            } catch (const std::invalid_argument&) {
                return Check(true, "invalid_argument thrown", "invalid_argument thrown");
            }
        }});
    Tests.push_back({"T04", "Empty Bloom filter",
        "New filter: 0 set bits, fill ratio 0, every query is false.",
        [] {
            BloomFilter f(1000, 5);
            bool Anytrue = f.Mightcontain("apple") || f.Mightcontain("") ||
                           f.Mightcontain("zebra");
            std::ostringstream Actual;
            Actual << "set=" << f.Getsetbitcount() << " fill=" << f.Getfillratio()
                   << " anyQueryTrue=" << Booltext(Anytrue);
            return Check(f.Getsetbitcount() == 0 && f.Getfillratio() == 0.0 && !Anytrue,
                         "set=0 fill=0 anyQueryTrue=false", Actual.str());
        }});
    Tests.push_back({"T05", "Single inserted element",
        "After add(\"hello\"), might_contain(\"hello\") is true.",
        [] {
            BloomFilter f(1000, 5);
            f.Add("hello");
            bool Found = f.Mightcontain("hello");
            return Check(Found, "true", Booltext(Found));
        }});
    Tests.push_back({"T06", "Multiple inserted elements",
        "Insert 10 fixed words; all 10 queries return true.",
        [] {
            const std::vector<std::string> Words = {"apple", "banana", "cherry", "date",
                "elder", "fig", "grape", "honeydew", "kiwi", "lemon"};
            BloomFilter f(500, 4);
            for (const auto& w : Words) {
                f.Add(w);
            }
            std::size_t Found = 0;
            for (const auto& w : Words) {
                Found += f.Mightcontain(w) ? 1 : 0;
            }
            return Check(Found == Words.size(), "10 of 10 found",
                         std::to_string(Found) + " of 10 found");
        }});
    // Inserted items must never return false.
    Tests.push_back({"T07", "No false negatives (small dataset)",
        "Insert 1000 generated words (m = 10000, k = 4); all 1000 return true.",
        [] {
            DataGenerator Gen(42);
            Dataset Data = Gen.Generate(1000, 0);
            BloomFilter f(10000, 4);
            for (const auto& w : Data.Members) {
                f.Add(w);
            }
            std::size_t Missing = 0;
            for (const auto& w : Data.Members) {
                Missing += f.Mightcontain(w) ? 0 : 1;
            }
            return Check(Missing == 0, "0 false negatives",
                         std::to_string(Missing) + " false negatives");
        }});
    // Duplicate insertion must not change the bit array.
    Tests.push_back({"T08", "Duplicate insertion keeps bit pattern",
        "add(\"same\") once vs 1000 times gives identical bits and set count.",
        [] {
            BloomFilter Once(64, 3), Many(64, 3);
            Once.Add("same");
            for (int i = 0; i < 1000; ++i) {
                Many.Add("same");
            }
            bool Same = Once.Getbitarraystring() == Many.Getbitarraystring() &&
                        Once.Getsetbitcount() == Many.Getsetbitcount();
            return Check(Same, "identical bits", Same ? "identical bits" : "different bits");
        }});
    Tests.push_back({"T09", "Queries do not modify the filter",
        "1000 might_contain() calls leave bits and set count unchanged.",
        [] {
            BloomFilter f(64, 3);
            f.Add("alpha");
            f.Add("beta");
            const std::string Before = f.Getbitarraystring();
            const std::size_t Setbefore = f.Getsetbitcount();
            for (int i = 0; i < 1000; ++i) {
                f.Mightcontain("query" + std::to_string(i));
            }
            bool Same = Before == f.Getbitarraystring() && Setbefore == f.Getsetbitcount();
            return Check(Same, "unchanged", Same ? "unchanged" : "changed");
        }});
    Tests.push_back({"T10", "Empty string as an item",
        "The empty string can be added and is then found.",
        [] {
            BloomFilter f(100, 3);
            f.Add("");
            bool Found = f.Mightcontain("");
            return Check(Found && f.Getsetbitcount() > 0, "found, set bits > 0",
                         std::string(Found ? "found" : "not found") + ", set bits = " +
                             std::to_string(f.Getsetbitcount()));
        }});
    Tests.push_back({"T11", "Case-sensitive strings",
        "\"Apple\" and \"apple\" have different base hashes and different indices (m = 1009).",
        [] {
            BloomFilter f(1009, 3);
            bool Hashesdiffer = Fnv1a64("Apple") != Fnv1a64("apple") &&
                                Djb2_64("Apple") != Djb2_64("apple");
            bool Indicesdiffer = f.Gethashindices("Apple") != f.Gethashindices("apple");
            return Check(Hashesdiffer && Indicesdiffer, "different hashes and indices",
                         "hashesDiffer=" + Booltext(Hashesdiffer) +
                             " indicesDiffer=" + Booltext(Indicesdiffer));
        }});
    Tests.push_back({"T12", "Deterministic hashing",
        "Same item gives the same indices on repeated calls and in two separate filters.",
        [] {
            BloomFilter a(997, 5), b(997, 5);
            bool Same = a.Gethashindices("bloom") == a.Gethashindices("bloom") &&
                        a.Gethashindices("bloom") == b.Gethashindices("bloom");
            return Check(Same, "same indices", Same ? "same indices" : "different indices");
        }});
    Tests.push_back({"T13", "FNV-1a reference values",
        "fnv1a64 of \"\", \"a\", \"foobar\" equals the published test vectors.",
        [] {
            bool Ok = Fnv1a64("") == 0xcbf29ce484222325ULL &&
                      Fnv1a64("a") == 0xaf63dc4c8601ec8cULL &&
                      Fnv1a64("foobar") == 0x85944171f73967e8ULL;
            std::ostringstream Actual;
            Actual << std::hex << Fnv1a64("") << " " << Fnv1a64("a") << " " << Fnv1a64("foobar");
            return Check(Ok, "cbf29ce484222325 af63dc4c8601ec8c 85944171f73967e8", Actual.str());
        }});
    Tests.push_back({"T14", "DJB2 values computed by hand",
        "djb2(\"\") = 5381, djb2(\"a\") = 5381*33+97 = 177670, djb2(\"ab\") = 177670*33+98 = 5863208.",
        [] {
            std::ostringstream Actual;
            Actual << Djb2_64("") << " " << Djb2_64("a") << " " << Djb2_64("ab");
            return Check(Actual.str() == "5381 177670 5863208", "5381 177670 5863208",
                         Actual.str());
        }});
    Tests.push_back({"T15", "All indices within bounds",
        "For m in {1, 2, 7, 10, 64, 1009} and 500 words, every index is in [0, m-1].",
        [] {
            DataGenerator Gen(7);
            Dataset Data = Gen.Generate(500, 0);
            const std::vector<std::size_t> Sizes = {1, 2, 7, 10, 64, 1009};
            std::size_t Bad = 0;
            for (std::size_t m : Sizes) {
                BloomFilter f(m, 6);
                for (const auto& w : Data.Members)
                    for (std::size_t Idx : f.Gethashindices(w))
                        if (Idx >= m) {
                            ++Bad;
                        }
            }
            return Check(Bad == 0, "0 out-of-range indices",
                         std::to_string(Bad) + " out-of-range indices");
        }});
    Tests.push_back({"T16", "Exactly k indices",
        "getHashIndices returns k values for k = 1, 3, 7, 20.",
        [] {
            std::string Actual;
            bool Ok = true;
            for (std::size_t k : {1u, 3u, 7u, 20u}) {
                BloomFilter f(101, k);
                std::size_t n = f.Gethashindices("word").size();
                Ok = Ok && (n == k);
                Actual += std::to_string(n) + " ";
            }
            return Check(Ok, "1 3 7 20 ", Actual);
        }});
    Tests.push_back({"T17", "Double hashing formula",
        "Indices equal (h1 + i*h2) mod m computed directly with exact values (m = 1009, k = 5).",
        [] {
            const std::string Word = "formula";
            const std::uint64_t m = 1009;
            const std::uint64_t H1 = Fnv1a64(Word) % m;
            std::uint64_t H2 = Djb2_64(Word) % m;
            if (H2 == 0) {
                H2 = 1;
            }
            std::vector<std::size_t> Expected;
            for (std::uint64_t i = 0; i < 5; ++i)
                Expected.push_back(static_cast<std::size_t>((H1 + i * H2) % m)); // Small values, no overflow
            BloomFilter f(1009, 5, HashStrategy::STANDARD); // Expected values use the Standard hashes
            std::vector<std::size_t> Actual = f.Gethashindices(Word);
            return Check(Actual == Expected, Tostring(Expected), Tostring(Actual));
        }});
    Tests.push_back({"T18", "Zero step is replaced by 1",
        "Hasher gives h1 = 3, h2 = 20, m = 10: step 20 mod 10 = 0 becomes 1, indices [3, 4, 5].",
        [] {
            BloomFilter f(10, 3, &Zerostephasher);
            std::vector<std::size_t> Actual = f.Gethashindices("anything");
            return Check(Actual == std::vector<std::size_t>{3, 4, 5}, "[3, 4, 5]", Tostring(Actual));
        }});
    Tests.push_back({"T19", "Set bit count and fill ratio",
        "Set bit count equals the number of '1' in the bit string; fill = set / m.",
        [] {
            BloomFilter f(50, 3);
            f.Add("one");
            f.Add("two");
            f.Add("three");
            std::size_t Ones = 0;
            for (char c : f.Getbitarraystring()) {
                Ones += (c == '1') ? 1 : 0;
            }
            double Expectedfill = static_cast<double>(Ones) / 50.0;
            bool Ok = Ones == f.Getsetbitcount() && Expectedfill == f.Getfillratio();
            std::ostringstream Actual;
            Actual << "ones=" << Ones << " setCount=" << f.Getsetbitcount()
                   << " fill=" << f.Getfillratio();
            return Check(Ok, "setCount = ones, fill = ones/50", Actual.str());
        }});
    // Saturated filter: every non-member becomes a false positive.
    Tests.push_back({"T20", "Very small bit array (m = 1)",
        "With m = 1, after one insert the only bit is 1, so any query returns true.",
        [] {
            BloomFilter f(1, 3);
            f.Add("x");
            bool Fp = f.Mightcontain("never-added");
            return Check(Fp && f.Getfillratio() == 1.0, "fill=1, query true (false positive)",
                         "fill=" + std::to_string(f.Getfillratio()) + ", query " + Booltext(Fp));
        }});
    Tests.push_back({"T21", "Full hash collision (toy hash)",
        "Toy hash: \"abc\" and \"acb\" have equal h1 and h2, so equal indices; adding one makes the other positive.",
        [] {
            BloomFilter f(10, 3, &Toybasehashes);
            bool Sameidx = f.Gethashindices("abc") == f.Gethashindices("acb");
            f.Add("abc");
            bool Positive = f.Mightcontain("acb");
            return Check(Sameidx && Positive, "same indices, acb possibly present",
                         "sameIdx=" + Booltext(Sameidx) + " acbPositive=" + Booltext(Positive));
        }});
    Tests.push_back({"T22", "Hand trace (toy): bit array",
        "Toy hash, m = 10, k = 3. cat -> [2,4,6], dog -> [4,7,0]. Expected bits 1010101100.",
        [] {
            BloomFilter f(10, 3, &Toybasehashes);
            bool Idxok = f.Gethashindices("cat") == std::vector<std::size_t>{2, 4, 6} &&
                         f.Gethashindices("dog") == std::vector<std::size_t>{4, 7, 0};
            f.Add("cat");
            f.Add("dog");
            return Check(Idxok && f.Getbitarraystring() == "1010101100",
                         "indices ok, bits 1010101100",
                         std::string(Idxok ? "indices ok" : "indices wrong") + ", bits " +
                             f.Getbitarraystring());
        }});
    // A non-member may produce a false positive.
    Tests.push_back({"T23", "Hand trace (toy): false positive",
        "\"sun\" (never inserted) -> [2,6,0], all bits 1, so might_contain is true.",
        [] {
            BloomFilter f(10, 3, &Toybasehashes);
            f.Add("cat");
            f.Add("dog");
            bool Idxok = f.Gethashindices("sun") == std::vector<std::size_t>{2, 6, 0};
            bool Positive = f.Mightcontain("sun");
            return Check(Idxok && Positive, "indices [2, 6, 0], true",
                         "indices " + Tostring(f.Gethashindices("sun")) + ", " + Booltext(Positive));
        }});
    Tests.push_back({"T24", "Hand trace (toy): true negatives",
        "\"fox\" -> [3,8,3] and \"pig\" -> [0,1,2] hit a 0 bit, so both are false.",
        [] {
            BloomFilter f(10, 3, &Toybasehashes);
            f.Add("cat");
            f.Add("dog");
            bool Fox = f.Mightcontain("fox");
            bool Pig = f.Mightcontain("pig");
            bool Idxok = f.Gethashindices("fox") == std::vector<std::size_t>{3, 8, 3} &&
                         f.Gethashindices("pig") == std::vector<std::size_t>{0, 1, 2};
            return Check(Idxok && !Fox && !Pig, "indices ok, fox false, pig false",
                         std::string(Idxok ? "indices ok" : "indices wrong") + ", fox " +
                             Booltext(Fox) + ", pig " + Booltext(Pig));
        }});
    Tests.push_back({"T25", "Production hash vs independent values",
        "m = 10, k = 3. Python gave cat [1,6,1], dog [3,6,9], bits 0101001001; acb is a false positive, fox is a true negative.",
        [] {
            BloomFilter f(10, 3, HashStrategy::STANDARD); // Python values are for the Standard hashes
            bool Baseok = Fnv1a64("cat") == 17718013163177550631ULL &&
                          Djb2_64("cat") == 193488125ULL &&
                          Fnv1a64("dog") == 14604957094952335593ULL &&
                          Djb2_64("dog") == 193489663ULL;
            bool Idxok = f.Gethashindices("cat") == std::vector<std::size_t>{1, 6, 1} &&
                         f.Gethashindices("dog") == std::vector<std::size_t>{3, 6, 9};
            f.Add("cat");
            f.Add("dog");
            bool Bitsok = f.Getbitarraystring() == "0101001001";
            bool Acb = f.Mightcontain("acb");
            bool Fox = f.Mightcontain("fox");
            bool Ok = Baseok && Idxok && Bitsok && Acb && !Fox;
            return Check(Ok, "base ok, indices ok, bits 0101001001, acb true, fox false",
                         std::string("base ") + (Baseok ? "ok" : "WRONG") + ", indices " +
                             (Idxok ? "ok" : "WRONG") + ", bits " + f.Getbitarraystring() +
                             ", acb " + Booltext(Acb) + ", fox " + Booltext(Fox));
        }});
    Tests.push_back({"T26", "clear() resets the filter",
        "After clear(): 0 set bits, 0 inserts, previous item no longer found.",
        [] {
            BloomFilter f(100, 3);
            f.Add("temp");
            f.Clear();
            bool Found = f.Mightcontain("temp");
            std::ostringstream Actual;
            Actual << "set=" << f.Getsetbitcount() << " inserts=" << f.Getinsertcount()
                   << " found=" << Booltext(Found);
            return Check(f.Getsetbitcount() == 0 && f.Getinsertcount() == 0 && !Found,
                         "set=0 inserts=0 found=false", Actual.str());
        }});
    Tests.push_back({"T27", "Large bit array is not printed",
        "getBitArrayString() throws std::length_error when m > 128.",
        [] {
            BloomFilter f(1000, 3);
            try {
                f.Getbitarraystring();
                return Check(false, "length_error thrown", "no exception");
            } catch (const std::length_error&) {
                return Check(true, "length_error thrown", "length_error thrown");
            }
        }});
    Tests.push_back({"T28", "DataGenerator: sizes, distinct, no overlap",
        "generate(200, 300): 200 distinct members, 300 distinct non-members, zero overlap.",
        [] {
            DataGenerator Gen(2026);
            Dataset d = Gen.Generate(200, 300);
            bool Valid = DataGenerator::Isvaliddataset(d);
            std::ostringstream Actual;
            Actual << d.Members.size() << " members, " << d.Nonmembers.size()
                   << " non-members, valid=" << Booltext(Valid);
            return Check(d.Members.size() == 200 && d.Nonmembers.size() == 300 && Valid,
                         "200 members, 300 non-members, valid=true", Actual.str());
        }});
    Tests.push_back({"T29", "DataGenerator: reproducible with seed",
        "Same seed gives identical data; a different seed gives different data.",
        [] {
            Dataset a = DataGenerator(99).Generate(50, 50);
            Dataset b = DataGenerator(99).Generate(50, 50);
            Dataset c = DataGenerator(100).Generate(50, 50);
            bool Same = a.Members == b.Members && a.Nonmembers == b.Nonmembers;
            bool Differ = a.Members != c.Members;
            return Check(Same && Differ, "same seed equal, other seed different",
                         "sameSeedEqual=" + Booltext(Same) + " otherSeedDifferent=" + Booltext(Differ));
        }});
    Tests.push_back({"T30", "Non-members are not all assumed negative",
        "m = 64, k = 3, 40 members, 200 non-members. Counts positives honestly; members must all be found.",
        [] {
            Dataset d = DataGenerator(5).Generate(40, 200);
            BloomFilter f(64, 3);
            for (const auto& w : d.Members) {
                f.Add(w);
            }
            std::size_t Missing = 0, Falsepositives = 0;
            for (const auto& w : d.Members) {
                Missing += f.Mightcontain(w) ? 0 : 1;
            }
            for (const auto& w : d.Nonmembers) {
                Falsepositives += f.Mightcontain(w) ? 1 : 0;
            }
            // Inserted items must never return false; non-members may be false positives.
            return Check(Missing == 0, "0 false negatives (false positives allowed)",
                         std::to_string(Missing) + " false negatives, " +
                             std::to_string(Falsepositives) + " of 200 non-members positive");
        }});
    // Week 1.1 regression tests.
    Tests.push_back({"T31", "Null hasher is rejected",
        "BloomFilter(10, 3, nullptr) must throw std::invalid_argument.",
        [] {
            try {
                BloomFilter f(10, 3, nullptr);
                return Check(false, "invalid_argument thrown", "no exception");
            } catch (const std::invalid_argument&) {
                return Check(true, "invalid_argument thrown", "invalid_argument thrown");
            }
        }});
    Tests.push_back({"T32", "Excessively large m is rejected",
        "m = SIZE_MAX/2 + 1 must throw std::invalid_argument before any allocation.",
        [] {
            const std::size_t Toolarge = std::numeric_limits<std::size_t>::max() / 2 + 1;
            try {
                BloomFilter f(Toolarge, 3);
                return Check(false, "invalid_argument thrown", "no exception");
            } catch (const std::invalid_argument&) {
                return Check(true, "invalid_argument thrown", "invalid_argument thrown");
            } catch (const std::exception& e) {
                return Check(false, "invalid_argument thrown", std::string("other: ") + e.what());
            }
        }});
    Tests.push_back({"T33", "Empty generated dataset",
        "generate(0, 0) returns two empty lists and a valid dataset.",
        [] {
            Dataset d = DataGenerator(1).Generate(0, 0);
            bool Ok = d.Members.empty() && d.Nonmembers.empty() && DataGenerator::Isvaliddataset(d);
            return Check(Ok, "empty, valid", Ok ? "empty, valid" : "not empty or invalid");
        }});
    Tests.push_back({"T34", "Invalid generator lengths",
        "Lengths (0,5), (6,5) and (1,65) must each throw std::invalid_argument.",
        [] {
            int Thrown = 0;
            const std::size_t Bad[3][2] = {{0, 5}, {6, 5}, {1, 65}};
            for (const auto& Pair : Bad) {
                try {
                    DataGenerator g(1, Pair[0], Pair[1]);
                } catch (const std::invalid_argument&) {
                    ++Thrown;
                }
            }
            return Check(Thrown == 3, "3 of 3 rejected", std::to_string(Thrown) + " of 3 rejected");
        }});
    Tests.push_back({"T35", "Dense feasible dataset (14 of 26)",
        "DataGenerator(42,1,1).generate(13,1) succeeds: 13 + 1 distinct one-letter words, no overlap. (Failed in Week 1.)",
        [] {
            try {
                Dataset d = DataGenerator(42, 1, 1).Generate(13, 1);
                bool Oneletter = true;
                for (const auto& w : d.Members) {
                    Oneletter = Oneletter && w.size() == 1;
                }
                for (const auto& w : d.Nonmembers) {
                    Oneletter = Oneletter && w.size() == 1;
                }
                bool Ok = d.Members.size() == 13 && d.Nonmembers.size() == 1 && Oneletter &&
                          DataGenerator::Isvaliddataset(d);
                // Full capacity (26 of 26) must also work and be reproducible.
                Dataset Full1 = DataGenerator(7, 1, 1).Generate(20, 6);
                Dataset Full2 = DataGenerator(7, 1, 1).Generate(20, 6);
                bool Fullok = DataGenerator::Isvaliddataset(Full1) &&
                              Full1.Members == Full2.Members && Full1.Nonmembers == Full2.Nonmembers;
                return Check(Ok && Fullok, "14 of 26 ok; 26 of 26 ok and reproducible",
                             std::string("14 of 26 ") + (Ok ? "ok" : "WRONG") + "; 26 of 26 " +
                                 (Fullok ? "ok and reproducible" : "WRONG"));
            } catch (const std::exception& e) {
                return Check(false, "14 of 26 ok; 26 of 26 ok and reproducible",
                             std::string("exception: ") + e.what());
            }
        }});
    Tests.push_back({"T36", "Impossible distinct dataset is rejected",
        "Lengths 1..1 have 26 words. generate(20, 7) asks for 27 and must throw std::invalid_argument.",
        [] {
            try {
                DataGenerator(42, 1, 1).Generate(20, 7);
                return Check(false, "invalid_argument thrown", "no exception");
            } catch (const std::invalid_argument&) {
                return Check(true, "invalid_argument thrown", "invalid_argument thrown");
            }
        }});
    Tests.push_back({"T37", "Overflow-related input validation",
        "generate(SIZE_MAX, 1) throws invalid_argument (no overflow, no hang); lengths 1..64 capacity saturates and a small request works.",
        [] {
            bool Overflowrejected = false;
            try {
                DataGenerator(1).Generate(std::numeric_limits<std::size_t>::max(), 1);
            } catch (const std::invalid_argument&) {
                Overflowrejected = true;
            }
            bool Limitrejected = false;
            try {
                DataGenerator(1).Generate(DataGenerator::MAX_TOTAL_WORDS, 1);
            } catch (const std::invalid_argument&) {
                Limitrejected = true;
            }
            DataGenerator Wide(3, 1, 64);
            bool Saturated = Wide.Possiblewordcount() > 1000000000000ULL;
            Dataset d = Wide.Generate(50, 50);
            bool Smallok = DataGenerator::Isvaliddataset(d) && d.Members.size() == 50;
            bool Ok = Overflowrejected && Limitrejected && Saturated && Smallok;
            return Check(Ok, "overflow rejected, limit rejected, saturated, small ok",
                         std::string("overflow ") + (Overflowrejected ? "rejected" : "ACCEPTED") +
                             ", limit " + (Limitrejected ? "rejected" : "ACCEPTED") +
                             ", " + (Saturated ? "saturated" : "NOT saturated") +
                             ", small " + (Smallok ? "ok" : "WRONG"));
        }});
    // Optimized loops must match the index-list reference exactly.
    Tests.push_back({"T38", "Optimized add/query equal the index-list reference",
        "For m in {10, 64, 97, 100, 128} and k in {1, 3, 7}: bits from add() equal bits set via getHashIndices(), and might_contain() equals the reference on 500 non-members.",
        [] {
            Dataset d = DataGenerator(11).Generate(60, 500);
            std::size_t Mismatches = 0;
            for (std::size_t m : {10u, 64u, 97u, 100u, 128u}) {
                for (std::size_t k : {1u, 3u, 7u}) {
                    BloomFilter f(m, k);
                    std::vector<bool> Reference(m, false);
                    for (const auto& w : d.Members) {
                        f.Add(w);
                        for (std::size_t Idx : f.Gethashindices(w)) {
                            Reference[Idx] = true;
                        }
                    }
                    std::string Refbits;
                    for (bool b : Reference) {
                        Refbits.push_back(b ? '1' : '0');
                    }
                    if (Refbits != f.Getbitarraystring()) {
                        ++Mismatches;
                    }
                    for (const auto& w : d.Nonmembers) {
                        bool Expected = true;
                        for (std::size_t Idx : f.Gethashindices(w)) {
                            Expected = Expected && Reference[Idx];
                        }
                        if (Expected != f.Mightcontain(w)) {
                            ++Mismatches;
                        }
                    }
                }
            }
            return Check(Mismatches == 0, "0 mismatches", std::to_string(Mismatches) + " mismatches");
        }});
    Tests.push_back({"T39", "Strings with non-ASCII bytes",
        "Bytes C3 A9 and FF 80 61 62 63: hashes equal the independent Python values; items can be added and found.",
        [] {
            const std::string e = "\xC3\xA9";
            const std::string Raw = std::string("\xFF\x80") + "abc";
            bool Hashok = Fnv1a64(e) == 775207407765167617ULL && Djb2_64(e) == 5866513ULL &&
                          Fnv1a64(Raw) == 11765716754628327582ULL && Djb2_64(Raw) == 210894668490ULL;
            BloomFilter f(101, 4);
            f.Add(e);
            f.Add(Raw);
            bool Found = f.Mightcontain(e) && f.Mightcontain(Raw);
            bool Inrange = true;
            for (std::size_t Idx : f.Gethashindices(Raw)) {
                Inrange = Inrange && Idx < 101;
            }
            return Check(Hashok && Found && Inrange, "hashes ok, found, in range",
                         std::string("hashes ") + (Hashok ? "ok" : "WRONG") + ", " +
                             (Found ? "found" : "NOT found") + ", " + (Inrange ? "in range" : "OUT of range"));
        }});
    // Documents a known baseline defect, not a desired hash property.
    Tests.push_back({"T40", "Baseline parity correlation (documented weakness)",
        "Baseline only: lowest bit of FNV-1a equals lowest bit of DJB2 for 2000 generated words + edge strings. This documents a known defect, not a goal.",
        [] {
            Dataset d = DataGenerator(123, 1, 12).Generate(2000, 0);
            std::vector<std::string> Words = d.Members;
            Words.push_back("");
            Words.push_back(std::string("\xFF\x80") + "abc");
            std::size_t Equal = 0;
            for (const auto& w : Words)
                Equal += ((Fnv1a64(w) & 1ULL) == (Djb2_64(w) & 1ULL)) ? 1 : 0;
            return Check(Equal == Words.size(),
                         std::to_string(Words.size()) + " of " + std::to_string(Words.size()) + " equal",
                         std::to_string(Equal) + " of " + std::to_string(Words.size()) + " equal");
        }});
    Tests.push_back({"T41", "Experimental mixed hash breaks the parity link",
        "mixedBaseHashes: deterministic, indices in range, and lowest bits of h1/h2 differ for 30-70% of 2000 words.",
        [] {
            Dataset d = DataGenerator(123, 1, 12).Generate(2000, 0);
            std::size_t Differ = 0;
            bool Deterministic = true;
            BloomFilter f(1000, 5, &Mixedbasehashes);
            bool Inrange = true;
            for (const auto& w : d.Members) {
                BaseHashes a = Mixedbasehashes(w), b = Mixedbasehashes(w);
                Deterministic = Deterministic && a.H1 == b.H1 && a.H2 == b.H2;
                Differ += ((a.H1 & 1ULL) != (a.H2 & 1ULL)) ? 1 : 0;
                for (std::size_t Idx : f.Gethashindices(w)) {
                    Inrange = Inrange && Idx < 1000;
                }
            }
            bool Balanced = Differ >= 600 && Differ <= 1400;
            return Check(Deterministic && Inrange && Balanced,
                         "deterministic, in range, 600..1400 differ",
                         std::string(Deterministic ? "deterministic" : "NOT deterministic") + ", " +
                             (Inrange ? "in range" : "OUT of range") + ", " + std::to_string(Differ) + " differ");
        }});
    // Week 1 Final tests. Toy filter m = 11, k = 3 with "ant" and "bee" has bits 10011101000.
    Tests.push_back({"T42", "Query Trace - First Zero",
        "Toy m = 11, k = 3, ant + bee inserted. \"aab\" -> [6, 2, 9]: bit 6 is 0, so the query stops after 1 probe.",
        [] {
            BloomFilter F(11, 3, HashStrategy::TOY);
            F.Add("ant");
            F.Add("bee");
            const QueryResult R = F.Inspectquery("aab");
            const bool Ok = !R.Possiblypresent && R.Checkedbits == 1 &&
                            F.Gethashindices("aab") == std::vector<std::size_t>{6, 2, 9};
            return Check(Ok, "negative, 1 probe, indices [6, 2, 9]",
                         std::string(R.Possiblypresent ? "positive" : "negative") + ", " +
                             std::to_string(R.Checkedbits) + " probe(s), indices " + Tostring(F.Gethashindices("aab")));
        }});
    Tests.push_back({"T43", "Query Trace - Second Zero",
        "Same filter. \"fox\" -> [3, 8, 2]: bit 3 is 1, bit 8 is 0, so the query stops after 2 probes.",
        [] {
            BloomFilter F(11, 3, HashStrategy::TOY);
            F.Add("ant");
            F.Add("bee");
            const QueryResult R = F.Inspectquery("fox");
            const bool Ok = !R.Possiblypresent && R.Checkedbits == 2;
            return Check(Ok, "negative, 2 probes",
                         std::string(R.Possiblypresent ? "positive" : "negative") + ", " +
                             std::to_string(R.Checkedbits) + " probes");
        }});
    // A positive answer checks all k bits; "atn" is a false positive.
    Tests.push_back({"T44", "Query Trace - All Bits Set",
        "Same filter. \"ant\" (member) and \"atn\" (non-member, same toy hash) both check 3/3 bits and are positive.",
        [] {
            BloomFilter F(11, 3, HashStrategy::TOY);
            F.Add("ant");
            F.Add("bee");
            const QueryResult A = F.Inspectquery("ant");
            const QueryResult B = F.Inspectquery("atn");
            const bool Ok = A.Possiblypresent && A.Checkedbits == 3 && B.Possiblypresent && B.Checkedbits == 3;
            return Check(Ok, "ant positive 3/3, atn positive 3/3",
                         "ant " + std::string(A.Possiblypresent ? "positive " : "negative ") +
                             std::to_string(A.Checkedbits) + "/3, atn " +
                             (B.Possiblypresent ? "positive " : "negative ") + std::to_string(B.Checkedbits) + "/3");
        }});
    Tests.push_back({"T45", "Membership Evaluation Counters",
        "Standard m = 2003, k = 4, 200 members, 300 non-members (seed 9). TP = 200, FN = 0, TN + FP = 300, totals consistent, FPR = FP / 300.",
        [] {
            const Dataset D = DataGenerator(9).Generate(200, 300);
            BloomFilter F(2003, 4, HashStrategy::STANDARD); // The recorded FP = 4 is for Standard
            for (const auto& W : D.Members) {
                F.Add(W);
            }
            const std::size_t Setbefore = F.Getsetbitcount();
            const ExperimentStats S = Evaluatemembership(F, D);
            // Independent count of positives among non-members.
            std::size_t Fp = 0;
            for (const auto& W : D.Nonmembers) {
                Fp += F.Mightcontain(W) ? 1 : 0;
            }
            const bool Ok = S.Gettruepositive() == 200 && S.Getfalsenegative() == 0 &&
                            S.Getfalsepositive() == Fp && S.Gettruenegative() == 300 - Fp &&
                            S.Gettotalqueries() == 500 && S.Getfalsepositiverate().has_value() &&
                            *S.Getfalsepositiverate() == static_cast<double>(Fp) / 300.0 &&
                            F.Getsetbitcount() == Setbefore; // Queries must not change the filter
            return Check(Ok, "TP=200 FN=0 FP=" + std::to_string(Fp) + " TN=" + std::to_string(300 - Fp) + " total=500",
                         "TP=" + std::to_string(S.Gettruepositive()) + " FN=" + std::to_string(S.Getfalsenegative()) +
                             " FP=" + std::to_string(S.Getfalsepositive()) + " TN=" + std::to_string(S.Gettruenegative()) +
                             " total=" + std::to_string(S.Gettotalqueries()));
        }});
    Tests.push_back({"T46", "Empty Non-member Set",
        "50 members, 0 non-members: FPR is undefined (no value), FNR = 0 is defined, total = 50.",
        [] {
            const Dataset D = DataGenerator(4).Generate(50, 0);
            BloomFilter F(500, 3);
            for (const auto& W : D.Members) {
                F.Add(W);
            }
            const ExperimentStats S = Evaluatemembership(F, D);
            const bool Ok = !S.Getfalsepositiverate().has_value() && S.Getfalsenegativerate().has_value() &&
                            *S.Getfalsenegativerate() == 0.0 && S.Gettotalqueries() == 50;
            return Check(Ok, "FPR undefined, FNR 0, total 50",
                         std::string("FPR ") + (S.Getfalsepositiverate() ? "defined" : "undefined") + ", FNR " +
                             (S.Getfalsenegativerate() ? std::to_string(*S.Getfalsenegativerate()) : "undefined") +
                             ", total " + std::to_string(S.Gettotalqueries()));
        }});
    Tests.push_back({"T47", "New Hand-Trace Verification",
        "Toy m = 11, k = 3. ant: h1=323 h2=7 -> [4,0,7], bits 10001001000. bee: h1=300 h2=1 -> [3,4,5], bits 10011101000. ant TP, bee TP, atn FP, fox TN; FPR = 1/2.",
        [] {
            BloomFilter F(11, 3, HashStrategy::TOY);
            const BaseHashes A = F.Getbasehashes("ant");
            const BaseHashes B = F.Getbasehashes("bee");
            bool Ok = A.H1 == 323 && A.H2 == 7 && B.H1 == 300 && B.H2 == 1 &&
                      F.Gethashindices("ant") == std::vector<std::size_t>{4, 0, 7} &&
                      F.Gethashindices("bee") == std::vector<std::size_t>{3, 4, 5};
            F.Add("ant");
            const std::string Afterant = F.Getbitarraystring();
            F.Add("bee");
            const std::string Afterbee = F.Getbitarraystring();
            Ok = Ok && Afterant == "10001001000" && Afterbee == "10011101000";
            ExperimentStats S;
            S.Recordresult(true, F.Mightcontain("ant"));
            S.Recordresult(true, F.Mightcontain("bee"));
            S.Recordresult(false, F.Mightcontain("atn"));
            S.Recordresult(false, F.Mightcontain("fox"));
            Ok = Ok && S.Gettruepositive() == 2 && S.Getfalsepositive() == 1 && S.Gettruenegative() == 1 &&
                 S.Getfalsenegative() == 0 && S.Getfalsepositiverate() && *S.Getfalsepositiverate() == 0.5;
            return Check(Ok, "bits 10001001000 / 10011101000, TP=2 TN=1 FP=1 FN=0, FPR=0.5",
                         "bits " + Afterant + " / " + Afterbee + ", TP=" + std::to_string(S.Gettruepositive()) +
                             " TN=" + std::to_string(S.Gettruenegative()) + " FP=" +
                             std::to_string(S.Getfalsepositive()) + " FN=" + std::to_string(S.Getfalsenegative()) +
                             ", FPR=" + (S.Getfalsepositiverate() ? std::to_string(*S.Getfalsepositiverate()) : "N/A"));
        }});
    Tests.push_back({"T48", "Hash Strategy Consistency",
        "Gethasher() maps STANDARD, MIXED, TOY to the three functions; a filter built from a strategy reports it and gives the same indices as one built from the function; CUSTOM is rejected.",
        [] {
            const HashStrategy List[] = {HashStrategy::STANDARD, HashStrategy::MIXED, HashStrategy::TOY};
            const BaseHasher Functions[] = {&Productionbasehashes, &Mixedbasehashes, &Toybasehashes};
            bool Ok = true;
            for (int i = 0; i < 3; ++i) {
                BloomFilter Bystrategy(1009, 5, List[i]);
                BloomFilter Byfunction(1009, 5, Functions[i]);
                Ok = Ok && Gethasher(List[i]) == Functions[i] && Bystrategy.Gethashstrategy() == List[i] &&
                     Byfunction.Gethashstrategy() == List[i] &&
                     Bystrategy.Gethashindices("strategy") == Byfunction.Gethashindices("strategy");
            }
            BloomFilter Custom(10, 3, &Zerostephasher);
            Ok = Ok && Custom.Gethashstrategy() == HashStrategy::CUSTOM;
            bool Rejected = false;
            try {
                BloomFilter Bad(10, 3, HashStrategy::CUSTOM);
            } catch (const std::invalid_argument&) {
                Rejected = true;
            }
            return Check(Ok && Rejected, "consistent, CUSTOM rejected",
                         std::string(Ok ? "consistent" : "INCONSISTENT") + ", CUSTOM " + (Rejected ? "rejected" : "accepted"));
        }});
    Tests.push_back({"T49", "Inspectquery() does not modify the filter",
        "1000 Inspectquery() calls leave the bit string, set count and insert count unchanged.",
        [] {
            BloomFilter F(97, 4);
            F.Add("alpha");
            F.Add("beta");
            const std::string Before = F.Getbitarraystring();
            const std::size_t Setbefore = F.Getsetbitcount();
            const std::size_t Insertbefore = F.Getinsertcount();
            for (int i = 0; i < 1000; ++i) {
                F.Inspectquery("probe" + std::to_string(i));
            }
            const bool Same = Before == F.Getbitarraystring() && Setbefore == F.Getsetbitcount() &&
                              Insertbefore == F.Getinsertcount();
            return Check(Same, "unchanged", Same ? "unchanged" : "changed");
        }});
    Tests.push_back({"T50", "Inspectquery, Mightcontain and add/might_contain agree",
        "For each strategy (m = 257, k = 5): filter A uses Add(), filter B uses add(); same bits. Inspectquery(), Mightcontain() and might_contain() agree on 500 non-members and 60 members.",
        [] {
            const Dataset D = DataGenerator(21).Generate(60, 500);
            std::size_t Mismatches = 0;
            for (HashStrategy S : {HashStrategy::STANDARD, HashStrategy::MIXED, HashStrategy::TOY}) {
                BloomFilter A(257, 5, S);
                BloomFilter B(257, 5, S);
                for (const auto& W : D.Members) {
                    A.Add(W);
                    B.add(W);
                }
                if (A.Getbitarraysize() != B.Getbitarraysize() || A.Getsetbitcount() != B.Getsetbitcount()) {
                    ++Mismatches;
                }
                for (std::size_t i = 0; i < 257; ++i) {
                    Mismatches += A.Getbit(i) != B.Getbit(i) ? 1 : 0;
                }
                std::vector<std::string> All = D.Members;
                All.insert(All.end(), D.Nonmembers.begin(), D.Nonmembers.end());
                for (const auto& W : All) {
                    const bool Inspect = A.Inspectquery(W).Possiblypresent;
                    if (Inspect != A.Mightcontain(W) || Inspect != A.might_contain(W)) {
                        ++Mismatches;
                    }
                }
            }
            return Check(Mismatches == 0, "0 mismatches", std::to_string(Mismatches) + " mismatches");
        }});
    // Checkedbits counts probes; with repeated positions it can exceed the distinct bits.
    Tests.push_back({"T51", "Duplicate hash positions",
        "Toy m = 10, k = 3: \"fox\" -> [3, 8, 3] (2 distinct bits). After Add(\"fox\"): 2 set bits, query checks 3 probes and is positive.",
        [] {
            BloomFilter F(10, 3, HashStrategy::TOY);
            F.Add("fox");
            const QueryResult R = F.Inspectquery("fox");
            const bool Ok = F.Gethashindices("fox") == std::vector<std::size_t>{3, 8, 3} && F.Getsetbitcount() == 2 &&
                            R.Possiblypresent && R.Checkedbits == 3;
            return Check(Ok, "2 set bits, 3 probes, positive",
                         std::to_string(F.Getsetbitcount()) + " set bits, " + std::to_string(R.Checkedbits) +
                             " probes, " + (R.Possiblypresent ? "positive" : "negative"));
        }});
    // No queries of a class means the rate is undefined, not 0%.
    Tests.push_back({"T52", "Zero-denominator handling",
        "Empty stats: total 0, FPR and FNR undefined. Only non-members recorded: FPR defined, FNR undefined.",
        [] {
            ExperimentStats Empty;
            ExperimentStats Onlynon;
            Onlynon.Recordresult(false, false);
            Onlynon.Recordresult(false, true);
            const bool Ok = Empty.Gettotalqueries() == 0 && !Empty.Getfalsepositiverate() &&
                            !Empty.Getfalsenegativerate() && Onlynon.Getfalsepositiverate() &&
                            *Onlynon.Getfalsepositiverate() == 0.5 && !Onlynon.Getfalsenegativerate();
            return Check(Ok, "empty: both undefined; non-members only: FPR 0.5, FNR undefined",
                         std::string("empty: ") + (Empty.Getfalsepositiverate() || Empty.Getfalsenegativerate() ? "WRONG" : "both undefined") +
                             "; non-members only: FPR " +
                             (Onlynon.Getfalsepositiverate() ? std::to_string(*Onlynon.Getfalsepositiverate()) : "undefined") +
                             ", FNR " + (Onlynon.Getfalsenegativerate() ? "defined" : "undefined"));
        }});
    Tests.push_back({"T53", "ExperimentStats Recordresult and Reset",
        "Record one of each case (TP, TN, FP, FN): counts 1/1/1/1, total 4. After Reset(): all 0 and both rates undefined.",
        [] {
            ExperimentStats S;
            S.Recordresult(true, true);
            S.Recordresult(false, false);
            S.Recordresult(false, true);
            S.Recordresult(true, false);
            const bool Counted = S.Gettruepositive() == 1 && S.Gettruenegative() == 1 && S.Getfalsepositive() == 1 &&
                                 S.Getfalsenegative() == 1 && S.Gettotalqueries() == 4;
            S.Reset();
            const bool Cleared = S.Gettotalqueries() == 0 && !S.Getfalsepositiverate() && !S.Getfalsenegativerate();
            return Check(Counted && Cleared, "1/1/1/1 total 4; reset to 0",
                         std::string(Counted ? "1/1/1/1 total 4" : "WRONG counts") + "; " + (Cleared ? "reset to 0" : "NOT reset"));
        }});
    // Rejected at the last probe: negative, but no probe was saved.
    Tests.push_back({"T54", "Last-probe rejection",
        "Toy m = 11, k = 3, ant + bee. \"aac\" -> [7, 3, 10]: bits 7 and 3 are 1, bit 10 is 0. Negative after 3 probes, 0 saved.",
        [] {
            BloomFilter F(11, 3, HashStrategy::TOY);
            F.Add("ant");
            F.Add("bee");
            const QueryResult R = F.Inspectquery("aac");
            const bool Ok = F.Gethashindices("aac") == std::vector<std::size_t>{7, 3, 10} && !R.Possiblypresent &&
                            R.Checkedbits == 3 && F.Gethashcount() - R.Checkedbits == 0;
            return Check(Ok, "negative, 3 probes, 0 saved",
                         std::string(R.Possiblypresent ? "positive" : "negative") + ", " + std::to_string(R.Checkedbits) +
                             " probes, " + std::to_string(F.Gethashcount() - R.Checkedbits) + " saved");
        }});
    Tests.push_back({"T55", "Reset keeps configuration and hash strategy",
        "For each strategy: insert 20 words, Clear(), then m, k and strategy are unchanged, all bits 0, and re-inserting gives the same bits as a new filter.",
        [] {
            const Dataset D = DataGenerator(77).Generate(20, 0);
            bool Ok = true;
            for (HashStrategy S : {HashStrategy::STANDARD, HashStrategy::MIXED, HashStrategy::TOY}) {
                BloomFilter F(101, 4, S);
                for (const auto& W : D.Members) {
                    F.Add(W);
                }
                F.Clear();
                Ok = Ok && F.Getbitarraysize() == 101 && F.Gethashcount() == 4 && F.Gethashstrategy() == S &&
                     F.Getsetbitcount() == 0 && F.Getinsertcount() == 0 &&
                     F.Getbitarraystring() == std::string(101 > BloomFilter::MAX_DISPLAY_BITS ? 0 : 101, '0');
                BloomFilter Fresh(101, 4, S);
                for (const auto& W : D.Members) {
                    F.Add(W);
                    Fresh.Add(W);
                }
                Ok = Ok && F.Getbitarraystring() == Fresh.Getbitarraystring();
            }
            return Check(Ok, "configuration kept, bits cleared, rebuild identical",
                         Ok ? "configuration kept, bits cleared, rebuild identical" : "MISMATCH");
        }});
    // Week 2 tests (AI-written). T56-T60: filter and hashing (Nhan's area).
    // T61-T69: data, statistics and experiments (Luan's area).
    // Expected values: tools/independent_hashes.py style checks done in Python (docs/week2/Hand_Trace_Answer_Key.md).
    Tests.push_back({"T56", "Week 2 hand trace D: early exit at every probe position",
        "Toy m=13 k=4, insert hat, ram. Queries hat, ink, jam, map, box, pen use 4,1,2,3,4,4 probes; pen is a FP.",
        [] {
            BloomFilter F(13, 4, HashStrategy::TOY);
            F.Add("hat");
            const std::string First = F.Getbitarraystring();
            F.Add("ram");
            const std::string Second = F.Getbitarraystring();
            std::ostringstream Actual;
            std::size_t Total = 0;
            for (const std::string Word : {"hat", "ink", "jam", "map", "box", "pen"}) {
                const QueryResult R = F.Inspectquery(Word);
                Actual << R.Checkedbits << (R.Possiblypresent ? "+" : "-") << " ";
                Total += R.Checkedbits;
            }
            Actual << "| " << First << " " << Second << " | total " << Total;
            const std::string Expected = "4+ 1- 2- 3- 4- 4+ | 1000011000001 1100111010011 | total 18";
            return Check(Actual.str() == Expected, Expected, Actual.str());
        }});
    Tests.push_back({"T57", "Double hashing step is constant and never 0",
        "For 500 words, 3 strategies and m in {2, 3, 13, 64, 500000, 500009}: indices < m and every gap equals the same nonzero step mod m.",
        [] {
            const Dataset D = DataGenerator(5).Generate(500, 0);
            std::size_t Bad = 0;
            for (HashStrategy S : {HashStrategy::STANDARD, HashStrategy::MIXED, HashStrategy::TOY}) {
                for (std::size_t m : {2, 3, 13, 64, 500000, 500009}) {
                    BloomFilter F(m, 6, S);
                    for (const std::string& W : D.Members) {
                        const std::vector<std::size_t> I = F.Gethashindices(W);
                        std::size_t Step = F.Getbasehashes(W).H2 % m;
                        if (Step == 0) {
                            Step = 1;
                        }
                        for (std::size_t i = 0; i < I.size(); ++i) {
                            const bool Inrange = I[i] < m;
                            const bool Gapok = i == 0 || (I[i - 1] + Step) % m == I[i];
                            if (!Inrange || !Gapok) {
                                ++Bad;
                            }
                        }
                    }
                }
            }
            return Check(Bad == 0, "0 bad indices", std::to_string(Bad) + " bad indices");
        }});
    Tests.push_back({"T58", "No early exit and no false negative for members at 50,000 items",
        "Mixed m=500000 k=7, seed 42: every one of the 50,000 inserted members checks all 7 bits and is found.",
        [] {
            const Dataset D = DataGenerator(42).Generate(50000, 0);
            BloomFilter F(500000, 7, HashStrategy::MIXED);
            for (const std::string& W : D.Members) {
                F.Add(W);
            }
            std::size_t Found = 0;
            std::size_t Probes = 0;
            for (const std::string& W : D.Members) {
                const QueryResult R = F.Inspectquery(W);
                Found += R.Possiblypresent ? 1 : 0;
                Probes += R.Checkedbits;
            }
            const bool Ok = Found == 50000 && Probes == 350000;
            return Check(Ok, "found 50000, probes 350000",
                         "found " + std::to_string(Found) + ", probes " + std::to_string(Probes));
        }});
    Tests.push_back({"T59", "Storage of the bit array",
        "Getstoragebytes() is at least ceil(m / 8) and at most one 64-bit word more, for 8 sizes of m.",
        [] {
            bool Ok = true;
            std::ostringstream Actual;
            for (std::size_t m : {1, 7, 8, 9, 64, 65, 500000, 500009}) {
                const BloomFilter F(m, 1);
                const std::size_t Need = (m + 7) / 8;
                const std::size_t Have = F.Getstoragebytes();
                Ok = Ok && Have >= Need && Have <= Need + 8;
                Actual << m << ":" << Have << " ";
            }
            return Check(Ok, "ceil(m/8) <= bytes <= ceil(m/8) + 8", Actual.str());
        }});
    Tests.push_back({"T60", "Parity link: even-hit share for even and prime m",
        "Standard k=7, 50,000 members: model share for even m = 0.5 + 0.5 * 3/7 = 0.7143; prime m about 0.5 (tolerance 0.01).",
        [] {
            const Dataset D = DataGenerator(42).Generate(50000, 0);
            const PositionStats Even = Analyzepositions(BloomFilter(500000, 7, HashStrategy::STANDARD), D.Members);
            const PositionStats Prime = Analyzepositions(BloomFilter(500009, 7, HashStrategy::STANDARD), D.Members);
            const double Evenshare = static_cast<double>(Even.Evenhits) / static_cast<double>(Even.Totalhits);
            const double Primeshare = static_cast<double>(Prime.Evenhits) / static_cast<double>(Prime.Totalhits);
            const bool Ok = std::fabs(Evenshare - 0.7143) < 0.01 && std::fabs(Primeshare - 0.5) < 0.01;
            std::ostringstream Actual;
            Actual << std::fixed << std::setprecision(4) << "even m " << Evenshare << ", prime m " << Primeshare;
            return Check(Ok, "even m ~0.7143, prime m ~0.5000", Actual.str());
        }});
    Tests.push_back({"T61", "Week 2 dataset: exactly 50,000 + 50,000, distinct, disjoint, reproducible",
        "Seed 42: sizes, no duplicates and no overlap (checked with std::set), same digest twice, other seed differs.",
        [] {
            const Dataset D = DataGenerator(42).Generate(50000, 50000);
            std::set<std::string> All(D.Members.begin(), D.Members.end());
            const std::size_t Distinctmembers = All.size();
            All.insert(D.Nonmembers.begin(), D.Nonmembers.end());
            const bool Sizes = D.Members.size() == 50000 && D.Nonmembers.size() == 50000;
            const bool Distinct = Distinctmembers == 50000 && All.size() == 100000;
            const bool Same = Datasetdigest(D) == Datasetdigest(DataGenerator(42).Generate(50000, 50000));
            const bool Different = Datasetdigest(D) != Datasetdigest(DataGenerator(43).Generate(50000, 50000));
            const bool Ok = Sizes && Distinct && Same && Different && DataGenerator::Isvaliddataset(D);
            return Check(Ok, "sizes ok, 100000 distinct, reproducible, seed-dependent",
                         Ok ? "sizes ok, 100000 distinct, reproducible, seed-dependent" : "FAILED");
        }});
    Tests.push_back({"T62", "Week 2 hand trace E: TP, TN, FP, FN, FPR and theory",
        "Toy m=17 k=3, insert cow, hen, owl, yak; query them and elk, emu, ape, ewe. Theory (1-e^(-12/17))^3 = 0.129806.",
        [] {
            BloomFilter F(17, 3, HashStrategy::TOY);
            for (const std::string Word : {"cow", "hen", "owl", "yak"}) {
                F.Add(Word);
            }
            ExperimentStats S;
            for (const std::string Word : {"cow", "hen", "owl", "yak"}) {
                S.Recordresult(true, F.Mightcontain(Word));
            }
            for (const std::string Word : {"elk", "emu", "ape", "ewe"}) {
                S.Recordresult(false, F.Mightcontain(Word));
            }
            const double Theory = Theoreticalfalsepositiverate(17, 3, 4);
            const bool Ok = F.Getbitarraystring() == "00100110111010011" && S.Gettruepositive() == 4 &&
                            S.Gettruenegative() == 3 && S.Getfalsepositive() == 1 && S.Getfalsenegative() == 0 &&
                            S.Getfalsepositiverate().value() == 0.25 && F.Getsetbitcount() == 9 &&
                            std::fabs(Theory - 0.129806) < 1e-6;
            std::ostringstream Actual;
            Actual << F.Getbitarraystring() << " TP=" << S.Gettruepositive() << " TN=" << S.Gettruenegative()
                   << " FP=" << S.Getfalsepositive() << " FN=" << S.Getfalsenegative() << " set=" << F.Getsetbitcount()
                   << " theory=" << std::fixed << std::setprecision(6) << Theory;
            return Check(Ok, "00100110111010011 TP=4 TN=3 FP=1 FN=0 set=9 theory=0.129806", Actual.str());
        }});
    Tests.push_back({"T63", "Experiment counters are consistent (E02, Mixed, seed 42)",
        "TP+FN=50000, TN+FP=50000, total 100000, FN=0, set bits <= m, probes <= max, accuracy and FPR match the counts.",
        [] {
            const Dataset D = DataGenerator(42).Generate(50000, 50000);
            const ExperimentResult R = Runexperiment({"E02", 500000, 3, HashStrategy::MIXED}, D, 42, 1);
            const bool Ok = R.Truepositive + R.Falsenegative == 50000 && R.Truenegative + R.Falsepositive == 50000 &&
                            R.Falsenegative == 0 && R.Setbits <= 500000 && R.Actualprobes <= R.Maxprobes &&
                            R.Maxprobes == 300000 && R.Savedprobes == R.Maxprobes - R.Actualprobes &&
                            R.Accuracy == static_cast<double>(R.Truepositive + R.Truenegative) / 100000.0 &&
                            R.Fpr == static_cast<double>(R.Falsepositive) / 50000.0 &&
                            R.Theoryfpr == Theoreticalfalsepositiverate(500000, 3, 50000);
            return Check(Ok, "all relations hold", Ok ? "all relations hold" : "a relation failed, FP=" +
                         std::to_string(R.Falsepositive));
        }});
    Tests.push_back({"T64", "Wilson 95% interval",
        "Values from Python: 399/50000 -> [0.007237, 0.008799]; 0/10 -> [0, 0.277540]; 5/20 -> [0.111860, 0.468705].",
        [] {
            const Interval A = Wilsoninterval(399, 50000);
            const Interval B = Wilsoninterval(0, 10);
            const Interval C = Wilsoninterval(5, 20);
            auto Near = [](double x, double y) {
                return std::fabs(x - y) < 1e-6;
            };
            const bool Ok = Near(A.Low, 0.007237) && Near(A.High, 0.008799) && Near(B.Low, 0.0) &&
                            Near(B.High, 0.277540) && Near(C.Low, 0.111860) && Near(C.High, 0.468705);
            std::ostringstream Actual;
            Actual << std::fixed << std::setprecision(6) << "[" << A.Low << ", " << A.High << "] [" << B.Low << ", "
                   << B.High << "] [" << C.Low << ", " << C.High << "]";
            return Check(Ok, "[0.007237, 0.008799] [0.000000, 0.277540] [0.111860, 0.468705]", Actual.str());
        }});
    Tests.push_back({"T65", "Theory formula and optimal k",
        "m=500000 k=7 n=50000 and m=1000 k=7 n=100 both give 0.008194 (same m/n); k_opt for m/n=10 is 6.9315.",
        [] {
            const double Big = Theoreticalfalsepositiverate(500000, 7, 50000);
            const double Small = Theoreticalfalsepositiverate(1000, 7, 100);
            const double Best = Optimalhashcount(500000, 50000);
            const bool Ok = std::fabs(Big - 0.008194) < 1e-6 && std::fabs(Small - 0.008194) < 1e-6 &&
                            std::fabs(Best - 6.931472) < 1e-6;
            std::ostringstream Actual;
            Actual << std::fixed << std::setprecision(6) << Big << ", " << Small << ", k_opt " << Best;
            return Check(Ok, "0.008194, 0.008194, k_opt 6.931472", Actual.str());
        }});
    Tests.push_back({"T66", "Prime check used for the prime m",
        "Isprime: 0, 1, 500000, 1000000 are not prime; 2, 13, 17, 500009, 999983 are prime.",
        [] {
            std::ostringstream Actual;
            for (std::size_t Value : {0, 1, 2, 13, 17, 500000, 500009, 999983, 1000000}) {
                Actual << (Isprime(Value) ? "P" : "-");
            }
            return Check(Actual.str() == "--PPP-PP-", "--PPP-PP-", Actual.str());
        }});
    Tests.push_back({"T67", "CSV row matches the result",
        "Header and row both have 35 columns; the FP and FN columns of the row equal the result counts.",
        [] {
            const Dataset D = DataGenerator(7).Generate(2000, 2000);
            const ExperimentResult R = Runexperiment({"T", 20000, 4, HashStrategy::STANDARD}, D, 7, 1);
            auto Split = [](const std::string& Line) {
                std::vector<std::string> Fields;
                std::stringstream In(Line);
                std::string Field;
                while (std::getline(In, Field, ',')) {
                    Fields.push_back(Field);
                }
                return Fields;
            };
            const std::vector<std::string> Head = Split(Resultcsvheader());
            const std::vector<std::string> Row = Split(Resultcsvrow(R));
            const bool Ok = Head.size() == 35 && Row.size() == 35 && Head[11] == "fp" && Head[12] == "fn" &&
                            Row[11] == std::to_string(R.Falsepositive) && Row[12] == "0";
            return Check(Ok, "35 / 35 columns, fp and fn match",
                         std::to_string(Head.size()) + " / " + std::to_string(Row.size()) + " columns, fp " +
                         (Row.size() > 11 ? Row[11] : "?"));
        }});
    Tests.push_back({"T68", "Experiment input validation",
        "Empty member list, empty non-member list, 0 timing repeats and m = 0 all throw std::invalid_argument.",
        [] {
            const Dataset D = DataGenerator(1).Generate(10, 10);
            Dataset Nomembers = D;
            Nomembers.Members.clear();
            Dataset Nononmembers = D;
            Nononmembers.Nonmembers.clear();
            std::size_t Thrown = 0;
            auto Expectthrow = [&Thrown](const std::function<void()>& Action) {
                try {
                    Action();
                } catch (const std::invalid_argument&) {
                    ++Thrown;
                }
            };
            Expectthrow([&] {
                Runexperiment({"X", 100, 2, HashStrategy::STANDARD}, Nomembers, 1);
            });
            Expectthrow([&] {
                Runexperiment({"X", 100, 2, HashStrategy::STANDARD}, Nononmembers, 1);
            });
            Expectthrow([&] {
                Runexperiment({"X", 100, 2, HashStrategy::STANDARD}, D, 1, 0);
            });
            Expectthrow([&] {
                Runexperiment({"X", 0, 2, HashStrategy::STANDARD}, D, 1);
            });
            return Check(Thrown == 4, "4 of 4 rejected", std::to_string(Thrown) + " of 4 rejected");
        }});
    Tests.push_back({"T69", "Mixed hash agrees with theory, Standard with even m does not (seed 42)",
        "E01-E08, 50,000 + 50,000: for Mixed the theory is inside the 99.9% Wilson interval in all 8 runs; for Standard E07 it is not.",
        [] {
            const Dataset D = DataGenerator(42).Generate(50000, 50000);
            std::size_t Inside = 0;
            for (const ExperimentConfig& C : Week2suite(HashStrategy::MIXED)) {
                const ExperimentResult R = Runexperiment(C, D, 42, 1);
                const Interval Wide = Wilsoninterval(R.Falsepositive, R.Nonmembercount, 3.2905);
                Inside += (R.Theoryfpr >= Wide.Low && R.Theoryfpr <= Wide.High) ? 1 : 0;
            }
            const ExperimentResult Standard = Runexperiment({"E07", 500000, 7, HashStrategy::STANDARD}, D, 42, 1);
            const Interval Wide = Wilsoninterval(Standard.Falsepositive, Standard.Nonmembercount, 3.2905);
            const bool Outside = Standard.Theoryfpr < Wide.Low;
            const bool Ok = Inside == 8 && Outside;
            return Check(Ok, "Mixed 8 of 8 inside, Standard E07 above theory",
                         "Mixed " + std::to_string(Inside) + " of 8 inside, Standard E07 " +
                             (Outside ? "above theory" : "not above"));
        }});
    // Own test written by Nguyen Trong Nhan (Week 2, with help from ChatGPT).
    Tests.push_back({"T-NHAN-01", "Query before and after insertion",
        "Check membership and probes before and after Add.",
        [] {
            BloomFilter F(17, 4, HashStrategy::TOY);
            QueryResult Before = F.Inspectquery("nhan");
            F.Add("nhan");
            QueryResult After = F.Inspectquery("nhan");
            bool Passed = !Before.Possiblypresent && Before.Checkedbits == 1 && After.Possiblypresent && After.Checkedbits == 4;
            std::ostringstream Actual;
            Actual << Booltext(Before.Possiblypresent) << ", "
                   << Before.Checkedbits << ", "
                   << Booltext(After.Possiblypresent) << ", "
                   << After.Checkedbits;
            return Check(Passed, "false, 1, true, 4", Actual.str());
        }});
    // Own test written by Phan Van Hai Luan (Week 2, with help from ChatGPT GPT-6.2).
    Tests.push_back({"T-LUAN-01", "FPR after additional true negatives",
        "Check FPR before and after recording more true negatives.",
        [] {
            ExperimentStats S;
            for (int i = 0; i < 3; ++i) {
                S.Recordresult(false, true);
            }
            S.Recordresult(false, false);
            const double Before = S.Getfalsepositiverate().value();
            for (int i = 0; i < 8; ++i) {
                S.Recordresult(false, false);
            }
            const double After = S.Getfalsepositiverate().value();
            const bool Passed = std::abs(Before - 0.75) < 1e-9
                && std::abs(After - 0.25) < 1e-9
                && After < Before
                && S.Getfalsepositive() == 3
                && S.Gettruenegative() == 9
                && S.Gettotalqueries() == 12;
            std::ostringstream Actual;
            Actual << Before << ", " << After << ", "
                   << S.Getfalsepositive() << ", " << S.Gettruenegative()
                   << ", " << S.Gettotalqueries();
            return Check(Passed, "0.75, 0.25, 3, 9, 12", Actual.str());
        }});
    Tests.push_back({"T70", "Week 3: word cleaning",
        "Normalizeword removes CR, trims spaces and tabs and lower-cases A-Z only: \"  Apple\\r\" -> \"apple\", \"\\tWORD \\r\" -> \"word\", \"\\r\" -> \"\", \"Don't\" -> \"don't\".",
        [] {
            const std::string Actual = Normalizeword("  Apple\r") + "|" + Normalizeword("\tWORD \r") + "|" +
                                       Normalizeword("\r") + "|" + Normalizeword("Don't");
            return Check(Actual == "apple|word||don't", "apple|word||don't", Actual);
        }});
    Tests.push_back({"T71", "Week 3: valid word rule",
        "Isvalidword accepts 1..64 letters a-z only: a, word, 64 letters are valid; empty, abc1, don't, naive with a non-ASCII byte, upper case, 65 letters are not.",
        [] {
            const bool Good = Isvalidword("a") && Isvalidword("word") && Isvalidword(std::string(64, 'z'));
            const bool Bad = !Isvalidword("") && !Isvalidword("abc1") && !Isvalidword("don't") &&
                             !Isvalidword("na\xc3\xafve") && !Isvalidword("Word") && !Isvalidword(std::string(65, 'z'));
            return Check(Good && Bad, "valid 3 of 3, rejected 6 of 6", std::string(Good ? "valid 3 of 3" : "valid FAILED") +
                         ", " + (Bad ? "rejected 6 of 6" : "rejection FAILED"));
        }});
    Tests.push_back({"T72", "Week 3: parsing blank lines, duplicates and bad lines",
        "Lines \"Cat\\r\", \"\", \"  dog \", \" cat\", \"DOG\", \"123\", \"bird\", \"\\r\" (hand count): 8 lines, 2 empty, 1 invalid, 2 duplicates, 1 CR, 2 normalized, kept cat,dog,bird.",
        [] {
            std::istringstream In("Cat\r\n\n  dog \n cat\nDOG\n123\nbird\n\r\n");
            WordlistStats S;
            const std::vector<std::string> Words = Parsewordlist(In, S);
            std::ostringstream Actual;
            Actual << S.Linesread << " " << S.Emptylines << " " << S.Invalidlines << " " << S.Duplicatelines << " "
                   << S.Crlines << " " << S.Normalizedlines << " " << S.Keptwords << " " << Joinwords(Words);
            return Check(Actual.str() == "8 2 1 2 1 2 3 cat,dog,bird", "8 2 1 2 1 2 3 cat,dog,bird", Actual.str());
        }});
    Tests.push_back({"T73", "Week 3: file errors",
        "Missing file -> std::runtime_error; empty file -> std::invalid_argument; file with only blank lines -> std::invalid_argument.",
        [] {
            WordlistStats S;
            std::string Actual;
            const std::string Missing = (std::filesystem::temp_directory_path() / "bloom_t73_missing.txt").string();
            std::filesystem::remove(Missing);
            try {
                Loadwordlist(Missing, S);
                Actual += "no error";
            } catch (const std::runtime_error&) {
                Actual += "missing: runtime_error";
            }
            try {
                Loadwordlist(Writetempfile("bloom_t73_empty.txt", ""), S);
                Actual += ", empty: no error";
            } catch (const std::invalid_argument&) {
                Actual += ", empty: invalid_argument";
            }
            try {
                Loadwordlist(Writetempfile("bloom_t73_blank.txt", "\r\n   \n\t\n"), S);
                Actual += ", blank: no error";
            } catch (const std::invalid_argument&) {
                Actual += ", blank: invalid_argument";
            }
            std::filesystem::remove(std::filesystem::temp_directory_path() / "bloom_t73_empty.txt");
            std::filesystem::remove(std::filesystem::temp_directory_path() / "bloom_t73_blank.txt");
            const std::string Expected = "missing: runtime_error, empty: invalid_argument, blank: invalid_argument";
            return Check(Actual == Expected, Expected, Actual);
        }});
    Tests.push_back({"T74", "Week 3: reading a valid file with Windows line ends",
        "File \"alpha\\r\\nBeta\\r\\nalpha\\r\\n\\r\\ngamma\\r\\n\" (hand count): 5 lines, 1 empty, 0 invalid, 1 duplicate, 3 CR, 1 normalized, kept alpha,beta,gamma.",
        [] {
            WordlistStats S;
            const std::string Path = Writetempfile("bloom_t74.txt", "alpha\r\nBeta\r\nalpha\r\n\r\ngamma\r\n");
            const std::vector<std::string> Words = Loadwordlist(Path, S);
            std::filesystem::remove(Path);
            std::ostringstream Actual;
            Actual << S.Linesread << " " << S.Emptylines << " " << S.Invalidlines << " " << S.Duplicatelines << " "
                   << S.Crlines << " " << S.Normalizedlines << " " << Joinwords(Words);
            return Check(Actual.str() == "5 1 0 1 3 1 alpha,beta,gamma", "5 1 0 1 3 1 alpha,beta,gamma", Actual.str());
        }});
    Tests.push_back({"T75", "Week 3: split sizes, disjoint, reproducible, errors",
        "Words a..t (20), Splitwords(5, 5, seed 42): first members h,b,l,n,c and non-members t,q,o,a,p (Python mt19937_64); disjoint; same again; seed 43 differs; 0 or too many words rejected.",
        [] {
            std::vector<std::string> Words;
            for (char Letter = 'a'; Letter <= 't'; ++Letter) {
                Words.push_back(std::string(1, Letter));
            }
            const Dataset D = Splitwords(Words, 5, 5, 42);
            const bool Valid = DataGenerator::Isvaliddataset(D) && D.Members.size() == 5 && D.Nonmembers.size() == 5;
            const bool Same = Joinwords(Splitwords(Words, 5, 5, 42).Members) == Joinwords(D.Members);
            const bool Other = Joinwords(Splitwords(Words, 5, 5, 43).Members) != Joinwords(D.Members);
            std::size_t Rejected = 0;
            for (const auto& Counts : std::vector<std::pair<std::size_t, std::size_t>>{{0, 5}, {5, 0}, {15, 6}}) {
                try {
                    Splitwords(Words, Counts.first, Counts.second, 42);
                } catch (const std::invalid_argument&) {
                    ++Rejected;
                }
            }
            std::ostringstream Actual;
            Actual << Joinwords(D.Members) << " | " << Joinwords(D.Nonmembers) << " | valid " << Booltext(Valid)
                   << ", same " << Booltext(Same) << ", other seed differs " << Booltext(Other) << ", rejected "
                   << Rejected << " of 3";
            const std::string Expected = "h,b,l,n,c | t,q,o,a,p | valid true, same true, other seed differs true, rejected 3 of 3";
            return Check(Actual.str() == Expected, Expected, Actual.str());
        }});
    Tests.push_back({"T76", "Week 3: default hash strategy is Mixed",
        "DEFAULT_HASH_STRATEGY is MIXED; BloomFilter(m, k) and ExperimentConfig use it; it gives the same positions as an explicit Mixed filter; Clear() keeps it; Standard and Toy stay available.",
        [] {
            BloomFilter Plain(1009, 7);
            const BloomFilter Mixed(1009, 7, HashStrategy::MIXED);
            const ExperimentConfig Config;
            bool Samepositions = true;
            for (const std::string Word : {"apple", "zebra", "bloom", ""}) {
                Samepositions = Samepositions && Plain.Gethashindices(Word) == Mixed.Gethashindices(Word);
            }
            Plain.Add("apple");
            Plain.Clear();
            const bool Ok = DEFAULT_HASH_STRATEGY == HashStrategy::MIXED && Plain.Gethashstrategy() == HashStrategy::MIXED &&
                            Config.Strategy == HashStrategy::MIXED && Samepositions &&
                            BloomFilter(10, 3, HashStrategy::STANDARD).Gethashstrategy() == HashStrategy::STANDARD &&
                            BloomFilter(10, 3, HashStrategy::TOY).Gethashstrategy() == HashStrategy::TOY;
            return Check(Ok, "default Mixed everywhere, Standard and Toy available",
                         Ok ? "default Mixed everywhere, Standard and Toy available" : "default strategy check failed, filter says " +
                         Getstrategyname(Plain.Gethashstrategy()));
        }});
    Tests.push_back({"T77", "Week 3: the real word list loads as documented",
        "data/real/words_alpha.txt: 370105 lines, 0 empty, 0 invalid, 0 duplicates, 370105 CR, 370105 kept; digest 0xf5ecdb358601833b (Python, tools/week3_independent_check.py).",
        [] {
            WordlistStats S;
            Dataset All;
            All.Members = Loadwordlist(Realwordfile(), S);
            std::ostringstream Actual;
            Actual << S.Linesread << " " << S.Emptylines << " " << S.Invalidlines << " " << S.Duplicatelines << " "
                   << S.Crlines << " " << S.Keptwords << " " << Hextext(Datasetdigest(All));
            const std::string Expected = "370105 0 0 0 370105 370105 0xf5ecdb358601833b";
            return Check(Actual.str() == Expected, Expected, Actual.str());
        }});
    Tests.push_back({"T78", "Week 3: real 50,000 + 50,000 split is disjoint and portable",
        "Seed 42: 50000 members, 50000 non-members, no duplicate, no overlap (checked with std::set), split digest 0x21898f4caecaf87f (Python mt19937_64 split).",
        [] {
            WordlistStats S;
            const Dataset D = Splitwords(Loadwordlist(Realwordfile(), S), 50000, 50000, 42);
            std::set<std::string> Seen(D.Members.begin(), D.Members.end());
            const std::size_t Memberdistinct = Seen.size();
            Seen.insert(D.Nonmembers.begin(), D.Nonmembers.end());
            std::ostringstream Actual;
            Actual << D.Members.size() << " " << D.Nonmembers.size() << " " << Memberdistinct << " " << Seen.size() << " "
                   << Hextext(Datasetdigest(D));
            const std::string Expected = "50000 50000 50000 100000 0x21898f4caecaf87f";
            return Check(Actual.str() == Expected, Expected, Actual.str());
        }});
    Tests.push_back({"T79", "Week 3: Standard vs Mixed on the same real data (E07, seed 42)",
        "Same members and non-members for both: FN = 0, counts add up, FP Standard 1117 and Mixed 360 (Python), Mixed below Standard, CSV row FP column equals the result.",
        [] {
            WordlistStats S;
            const Dataset D = Splitwords(Loadwordlist(Realwordfile(), S), 50000, 50000, 42);
            const ExperimentResult A = Runexperiment({"E07", 500000, 7, HashStrategy::STANDARD}, D, 42, 1);
            const ExperimentResult B = Runexperiment({"E07", 500000, 7, HashStrategy::MIXED}, D, 42, 1);
            auto Consistent = [](const ExperimentResult& R) {
                return R.Falsenegative == 0 && R.Truepositive == 50000 && R.Truenegative + R.Falsepositive == 50000 &&
                       R.Membercount == 50000 && R.Nonmembercount == 50000 && R.Setbits <= 500000;
            };
            std::string Csvfp;
            std::istringstream Row(Resultcsvrow(B));
            const std::string Header = Resultcsvheader();
            std::istringstream Names(Header);
            std::string Name;
            std::string Cell;
            while (std::getline(Names, Name, ',') && std::getline(Row, Cell, ',')) {
                if (Name == "fp") {
                    Csvfp = Cell;
                }
            }
            std::ostringstream Actual;
            Actual << "consistent " << Booltext(Consistent(A) && Consistent(B)) << ", FP Standard " << A.Falsepositive
                   << ", FP Mixed " << B.Falsepositive << ", Mixed lower " << Booltext(B.Falsepositive < A.Falsepositive)
                   << ", CSV fp " << Csvfp;
            const std::string Expected = "consistent true, FP Standard 1117, FP Mixed 360, Mixed lower true, CSV fp 360";
            return Check(Actual.str() == Expected, Expected, Actual.str());
        }});
    return Tests;
}

}

int main() {
    const std::vector<TestCase> Tests = Buildtests();
    std::size_t Passed = 0;
    std::cout << "BLOOM FILTER - AUTOMATED TESTS (WEEK 1 TO WEEK 3)\n";
    std::cout << "=====================================\n\n";
    if (!std::filesystem::exists(Realwordfile())) { // the word list is downloaded, not stored in the repository
        std::cout << "NOTE: " << Realwordfile() << " not found; T77-T79 need it.\n"
                  << "      Download it first: python tools/get_real_dataset.py\n\n";
    }
    for (const TestCase& Test : Tests) {
        Outcome Testoutcome{false, "", ""};
        try {
            Testoutcome = Test.Run();
        } catch (const std::exception& Error) {
            Testoutcome = Outcome{false, "no unexpected exception",
                              std::string("exception: ") + Error.what()};
        }
        if (Testoutcome.Passed) {
            ++Passed;
        }
        std::cout << "[" << Test.Id << "] " << Test.Name << "\n"
                  << "  Description : " << Test.Description << "\n"
                  << "  Expected    : " << Testoutcome.Expected << "\n"
                  << "  Actual      : " << Testoutcome.Actual << "\n"
                  << "  Status      : " << (Testoutcome.Passed ? "PASS" : "FAIL") << "\n\n";
    }
    const std::size_t Total = Tests.size();
    const std::size_t Failed = Total - Passed;
    std::cout << "=====================================\n"
              << "SUMMARY\n"
              << "  Total tests : " << Total << "\n"
              << "  Passed      : " << Passed << "\n"
              << "  Failed      : " << Failed << "\n"
              << "  Pass rate   : " << std::fixed << std::setprecision(1)
              << (100.0 * static_cast<double>(Passed) / static_cast<double>(Total)) << "%\n";
    return Failed == 0 ? 0 : 1;
}
