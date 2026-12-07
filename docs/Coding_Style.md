# Coding Style (applied 2026-12-07)

Status: applied to all C++ sources by Claude (AI) at the team's request. The algorithm, outputs and test results did not change (see results/style_refactor_check.txt).

## Rules

- Functions, methods, variables and data members: first letter upper case, the rest lower case, no underscores. Example: getHashIndices becomes Gethashindices.
- An underscore between two digits is kept so the name stays readable: djb2_64 becomes Djb2_64.
- Types (classes, structs, aliases) stay PascalCase: BloomFilter, DataGenerator, ProbeSequence, BaseHashes, BaseHasher, Dataset, Outcome, TestCase, Config.
- Constants: upper case with underscores. Example: kMaxDisplayBits becomes MAX_DISPLAY_BITS.
- Single-letter names stay as they are (i, j, k, m, n, f, d, c, w ...). m, k and n are the usual math symbols of a Bloom filter.
- Names from the C++ standard library are never renamed (std::string, push_back, size, count, ...). The namespace bloom and main are unchanged.
- No blank lines inside functions or class bodies. At most one blank line between functions. #include lines are written together.
- Short comments, preferably at the end of the line. No decorative separators and no comment on a closing namespace brace.
- std:: is written out; there is no using namespace std.

## Required API names

The project statement asks for add(item) and might_contain(item). BloomFilter keeps both names as one-line inline wrappers that call Add() and Mightcontain(). All project code uses Add() and Mightcontain().

## Name conflicts and the alternative names used

- Constructor parameter hasher would become Hasher, the same as the data member hasher_. It is named Hashfn.
- DataGenerator constructor parameters seed, minLength, maxLength would equal the members seed_, minLength_, maxLength_. They are named Seedvalue, Minimumlength, Maximumlength.
- Test-runner local variable outcome would become Outcome, the name of the struct type. It is named Testoutcome.
- Week 1 Final: the BloomFilter constructor parameter of type HashStrategy would shadow the member Strategy. It is named Selectedstrategy.
- No other conflicts were found. The compiler reports 0 warnings, also with -Wshadow.

## Renamed functions and methods (old -> new)

- add -> Add
- might_contain -> Mightcontain
- clear -> Clear
- getBitArraySize -> Getbitarraysize
- getHashCount -> Gethashcount
- getSetBitCount -> Getsetbitcount
- getFillRatio -> Getfillratio
- getInsertCount -> Getinsertcount
- getBaseHashes -> Getbasehashes
- getHashIndices -> Gethashindices
- getBitArrayString -> Getbitarraystring
- makeProbeSequence -> Makeprobesequence
- fnv1a64 -> Fnv1a64
- djb2_64 -> Djb2_64
- productionBaseHashes -> Productionbasehashes
- mix64 -> Mix64
- mixedBaseHashes -> Mixedbasehashes
- toyBaseHashes -> Toybasehashes
- generate -> Generate
- possibleWordCount -> Possiblewordcount
- isValidDataset -> Isvaliddataset
- generateRandom -> Generaterandom
- generateByEnumeration -> Generatebyenumeration
- saturatingAdd -> Saturatingadd
- saturatingMul -> Saturatingmul
- readLine -> Readline
- trim -> Trim
- parseNumber -> Parsenumber
- askNumber -> Asknumber
- printLine -> Printline
- indicesToString -> Indicestostring
- printBitArray -> Printbitarray
- printStatistics -> Printstatistics
- membershipText -> Membershiptext
- traceInsert -> Traceinsert
- traceQuery -> Tracequery
- runHandTrace -> Runhandtrace
- configureFilter -> Configurefilter
- insertItem -> Insertitem
- checkItem -> Checkitem
- toString -> Tostring
- boolText -> Booltext
- check -> Check
- zeroStepHasher -> Zerostephasher
- buildTests -> Buildtests
- theoryExact -> Theoryexact (renamed again to Theoryfinitem in Week 1 Final: the finite-m formula is also an approximation)
- theoryExp -> Theoryexp
- runGroup -> Rungroup
- parityReport -> Parityreport
- evenIndexReport -> Evenindexreport
- makeWord -> Makeword

## Renamed data members and struct fields (old -> new)

- bitCount_ -> Bitcount
- hashCount_ -> Hashcount
- hasher_ -> Hasher
- bits_ -> Bits
- setBitCount_ -> Setbitcount
- insertCount_ -> Insertcount
- seed_ -> Seed
- minLength_ -> Minlength
- maxLength_ -> Maxlength
- h1 -> H1
- h2 -> H2
- start -> Start
- step -> Step
- members -> Members
- nonMembers -> Nonmembers
- passed -> Passed
- expected -> Expected
- actual -> Actual
- id -> Id
- name -> Name
- description -> Description
- run -> Run

## Renamed constants (old -> new)

- kDefaultBits -> DEFAULT_BITS
- kDefaultHashes -> DEFAULT_HASHES
- kMaxBitCount -> MAX_BIT_COUNT
- kMaxBitsInDemo -> MAX_BITS_IN_DEMO
- kMaxDisplayBits -> MAX_DISPLAY_BITS
- kMaxEnumeratedWords -> MAX_ENUMERATED_WORDS
- kMaxHashesInDemo -> MAX_HASHES_IN_DEMO
- kMaxTotalWords -> MAX_TOTAL_WORDS
- kMaxWordLength -> MAX_WORD_LENGTH
- kOffsetBasis -> OFFSET_BASIS
- kPrime -> PRIME
- kSaturation -> SATURATION

## Renamed parameters and local variables (old -> new)

- acb -> Acb
- all -> All
- allEven -> Alleven
- allSameParityAsStart -> Allsameparityasstart
- anyTrue -> Anytrue
- attempts -> Attempts
- bad -> Bad
- balanced -> Balanced
- base -> Base
- baseOk -> Baseok
- before -> Before
- bitsOk -> Bitsok
- byte -> Byte
- capacity -> Capacity
- choice -> Choice
- cleaned -> Cleaned
- condition -> Condition
- configs -> Configs
- data -> Data
- deterministic -> Deterministic
- differ -> Differ
- equal -> Equal
- error -> Error
- even -> Even
- evenConfigs -> Evenconfigs
- expectedFill -> Expectedfill
- failed -> Failed
- falseNegatives -> Falsenegatives
- falsePositives -> Falsepositives
- filter -> Filter
- first -> First
- found -> Found
- fox -> Fox
- fp -> Fp
- full1 -> Full1
- full2 -> Full2
- fullOk -> Fullok
- gen -> Gen
- hash -> Hash
- hasher -> Hashfn
- hashesDiffer -> Hashesdiffer
- hashOk -> Hashok
- idx -> Idx
- idxOk -> Idxok
- index -> Index
- indices -> Indices
- indicesDiffer -> Indicesdiffer
- inRange -> Inrange
- item -> Item
- last -> Last
- len -> Len
- lengthRange -> Lengthrange
- limitRejected -> Limitrejected
- line -> Line
- many -> Many
- maxAttempts -> Maxattempts
- maxLength -> Maximumlength
- maxValue -> Maxvalue
- memberCount -> Membercount
- memberSet -> Memberset
- minLength -> Minimumlength
- minValue -> Minvalue
- mismatches -> Mismatches
- missing -> Missing
- needed -> Needed
- nonMemberCount -> Nonmembercount
- nonMemberSet -> Nonmemberset
- observed -> Observed
- ok -> Ok
- once -> Once
- oneLetter -> Oneletter
- ones -> Ones
- out -> Out
- outcome -> Testoutcome
- overflowRejected -> Overflowrejected
- pair -> Pair
- parsed -> Parsed
- pig -> Pig
- pos -> Pos
- positive -> Positive
- primeConfigs -> Primeconfigs
- prompt -> Prompt
- raw -> Raw
- real -> Real
- refBits -> Refbits
- reference -> Reference
- result -> Result
- rng -> Rng
- same -> Same
- sameBit0 -> Samebit0
- sameBit1 -> Samebit1
- sameIdx -> Sameidx
- saturated -> Saturated
- seed -> Seedvalue
- sequence -> Sequence
- setBefore -> Setbefore
- sizes -> Sizes
- smallOk -> Smallok
- spaces -> Spaces
- stream -> Stream
- succeeded -> Succeeded
- sum -> Sum
- test -> Test
- tests -> Tests
- text -> Text
- thrown -> Thrown
- title -> Title
- tooLarge -> Toolarge
- total -> Total
- toy -> Toy
- used -> Used
- valid -> Valid
- value -> Value
- values -> Values
- wide -> Wide
- word -> Word
- words -> Words

## Not renamed on purpose

- Text printed by the programs (menu, messages, test descriptions). Some test descriptions still mention old names such as getHashIndices() or might_contain(); changing them would change the saved test evidence.
- Include guard macros (BLOOM_BLOOM_FILTER_H and others).
- The Python script tools/independent_hashes.py (Python naming rules).
- Historical entries in docs/AI_Usage_Log.md and files in results/ (they record what existed at that time).

## Names added in Week 1 Final (already in this style)

- Types: QueryResult, ExperimentStats, HashStrategy (values STANDARD, MIXED, TOY, CUSTOM).
- BloomFilter: Inspectquery, Gethashstrategy, Getbit; members Strategy; QueryResult fields Possiblypresent, Checkedbits.
- HashFunctions: Gethasher, Getstrategyname.
- ExperimentStats: Recordresult, Reset, Gettruepositive, Gettruenegative, Getfalsepositive, Getfalsenegative, Gettotalqueries, Getmemberqueries, Getnonmemberqueries, Getfalsepositiverate, Getfalsenegativerate; members Truepositive, Truenegative, Falsepositive, Falsenegative; free functions Evaluatemembership, Theoreticalfalsepositiverate.
- Console: Printdashboard, Printfield, Fillbar, Percent, Ratetext, Outcomelabel, Asknumberdefault, Askyesno, Resetfilter, Membershipevaluation, Tracehandinsert, Tracehandquery, Asciitext.
- Getters and wrappers are written over several lines, never on one line.
