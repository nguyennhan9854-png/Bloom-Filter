// test_bloom.cpp
// Automated tests, no external library. Exit code 1 if any test fails.
// T01-T30: Week 1 tests (inputs and expected results unchanged). T31-T41: Week 1.1 regressions.
// T42-T55: Week 1 Final (Query Trace, ExperimentStats, new hand trace, hash strategies).
// Expected hash values come from tools/independent_hashes.py and the published
// FNV-1a test vectors, not from this C++ code.

#include <cstdint>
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
#include "ExperimentStats.h"
#include "HashFunctions.h"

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
            BloomFilter f(1009, 5);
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
            BloomFilter f(10, 3);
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
            BloomFilter F(2003, 4);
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
    return Tests;
}

}

int main() {
    const std::vector<TestCase> Tests = Buildtests();
    std::size_t Passed = 0;
    std::cout << "BLOOM FILTER - WEEK 1 AUTOMATED TESTS\n";
    std::cout << "=====================================\n\n";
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
