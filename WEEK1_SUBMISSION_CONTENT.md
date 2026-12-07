# Week 1 Submission Content

Copy each part into the matching field of the lecturer's weekly report form.
Format note: the lecturer's official README, rubric and submission instructions were not available, so the final format has not been fully verified.

## Field: Week

1

## Field: Attachment (optional)

Bloom-Filter-Week1-Ready-To-Submit.zip (source code, tests, report in MD/DOCX/PDF, Windows evidence). Optionally also docs/Week1_Report.pdf on its own.

## Field: Content (Markdown)

Copy everything between the two lines.

---

### Week 1 - Bloom Filter for Approximate Membership

**Team:** Nguyen Trong Nhan (25110047), Phan Van Hai Luan (25110040)
**Repository:** nguyennhan9854-png/Bloom-Filter

#### Done this week

- Bloom filter in C++17 with configurable bit-array size m and k hash positions.
- k positions from 2 base hashes (FNV-1a 64-bit and DJB2 64-bit) with double hashing; zero-step handled; no overflow.
- add(item) and might_contain(item) (as required), plus Inspectquery() that counts probes and stops at the first 0 bit.
- Three hash strategies: Standard, Mixed (MurmurHash3 fmix64), Toy (for hand tracing).
- ExperimentStats: TP, TN, FP, FN, FPR = FP / (FP + TN), FNR; undefined rates shown as N/A.
- BLOOM LAB console: dashboard, Query Trace, bit-array view, statistics, hand traces, reset, small Membership Evaluation.
- FPR derivation: FPR ~= (1 - e^(-kn/m))^k, optimal k = (m/n) ln 2, and why it is an approximation.
- Complexity: insert O(L + k), query best O(L + 1) and worst O(L + k), O(1) extra memory, m bits of storage.

#### Test results

- 55 automated tests: 55 PASS, 0 FAIL on Windows (log: results/week1_final_test_results_windows.txt) and on Linux.
- Windows compiler: g++.exe (Rev7, Built by MSYS2 project) 16.2.0 (MSYS2 UCRT64). Test exit code: 0.
- Small hand-traceable examples (m = 10 and m = 11, k = 3) match the program output (report Figures 1 to 3).
- Edge cases tested: empty filter, empty string, duplicates, m = 0, k = 0, m = 1, full collisions, zero denominators, last-probe rejection.
- No false negatives in any run.
- Small Membership Evaluation on Windows (Mixed, m = 1000, k = 7, 100 + 100 words): FP = 1, FPR = 1.00%, theory ~= 0.819%.

#### Evidence

- Report: docs/Week1_Report.md (also .docx and .pdf), 12 Windows screenshots and 3 handwritten Part C photos with captions.
- Logs: results/ folder.

#### Not done yet (planned)

- Week 2: official 50,000 + 50,000 experiment and at least 4 (m, k) settings.
- Week 3: measured vs theoretical FPR analysis and a realistic use case.
- Known hash issue: with an even m, the FNV-1a/DJB2 parity link raises the FPR; a prime m or the mixed hash fixes it in our diagnostic (docs/Hash_Quality_Review.md).

#### Student work still open

- Self-Explanation answers (to be done if the lecturer requires them) and Luan's own test run on his computer.
- Done on 2026-12-07: handwritten hand-trace Part C by Luan (copied from an AI reference sheet, checked against the program).

---

## Field: AI used?

Yes.

## Fields: AI tool, version/model, prompts, AI-generated content, student-edited part

Use AI_DECLARATION_WEEK1.md. It has one block for Claude and one for ChatGPT with exactly these fields.
Short version, if the form allows only one entry:

- AI tool: Claude (Anthropic) and ChatGPT (OpenAI).
- Version/model: Claude Opus 5.5; ChatGPT GPT-6.2.
- Prompts: 14 prompts to Claude on 2026-12-07 and the ChatGPT prompts by purpose (both listed in AI_DECLARATION_WEEK1.md; exact ChatGPT texts kept in the chat history).
- AI-generated content: all source code, all 55 tests, all documents and the report; ChatGPT: specifications, an independent review, screenshot selection.
- Student-edited/completed part: Nguyen Trong Nhan wrote and sent the prompts, built and ran the program and tests on Windows, saved the Windows test log, compiler version and exit code, and took the screenshots. Phan Van Hai Luan wrote hand-trace Part C on paper (copied from an AI reference sheet, with the early-exit line added). No student-written code; Self-Explanation answers are not done yet.
