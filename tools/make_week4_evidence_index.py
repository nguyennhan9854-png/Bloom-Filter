"""Writes docs/week4/Evidence_Index.md with the full SHA-256 of every listed file.

Each entry is checked: the script stops with an error if a file is missing, so the index never lists a
file that does not exist. Run it after every evidence file is final. Written by Claude (AI).
Usage: python tools/make_week4_evidence_index.py
"""
import hashlib
import os
import sys

OUT = os.path.join("docs", "week4", "Evidence_Index.md")
AI = "Claude (AI)"
D = "2026-12-26"
ENTRIES = [
    ("W4-E01", "R27", "results/week4/sanitizer/week3_baseline_sanitizer_build.txt", "Sanitizer build log on 8cde18d: flags on all compile and link commands, ldd, 3 canaries detected", AI),
    ("W4-E02", "R27", "results/week4/sanitizer/week3_baseline_sanitizer_tests.txt", "bloom_tests and CTest under ASan+UBSan+LSan on 8cde18d: 81/81, 0 reports, stdout, stderr, exit codes", AI),
    ("W4-E03", "R27", "results/week4/sanitizer/week3_baseline_sanitizer_experiments.txt", "bloom_week3 full run, 4 bad-input runs, console smoke test under sanitizers on 8cde18d: 0 reports", AI),
    ("W4-E04", "R27", "results/week4/sanitizer/script_self_check.txt", "Sanitizer script reports FAILED on a copy with a planted bug", AI),
    ("W4-E05", "R27", "results/week4/sanitizer/week4_final_sanitizer_build.txt", "Sanitizer build log on the final Week 4 commit", AI),
    ("W4-E06", "R27", "results/week4/sanitizer/week4_final_sanitizer_tests.txt", "Tests under sanitizers on the final Week 4 commit: 81/81, 0 reports", AI),
    ("W4-E07", "R27", "results/week4/sanitizer/week4_final_sanitizer_experiments.txt", "Experiments and bad input under sanitizers on the final Week 4 commit", AI),
    ("W4-E08", "R27", "docs/week4/Sanitizer_Verification.md", "Cause of the W3-03 problem, method, results, limits", AI),
    ("W4-E09", "R29", "results/week4/regression/regression_summary.txt", "Final regression: 18 checks with commit and environment", AI),
    ("W4-E10", "R29", "results/week4/regression/tests_release.txt", "bloom_tests output, Release build", AI),
    ("W4-E11", "R29", "results/week4/regression/tests_debug.txt", "bloom_tests output, Debug build", AI),
    ("W4-E12", "R29", "results/week4/regression/build_release.txt", "Release build output (0 warnings)", AI),
    ("W4-E13", "R29", "results/week4/regression/build_debug.txt", "Debug build output (0 warnings)", AI),
    ("W4-E14", "R13-R15", "results/week4/regression/week2_run.txt", "bloom_week2 rerun output", AI),
    ("W4-E15", "R13-R15", "results/week4/regression/week3_run.txt", "bloom_week3 rerun output", AI),
    ("W4-E16", "R12", "results/week4/regression/week2_independent_check.txt", "Week 2 independent Python check", AI),
    ("W4-E17", "R24", "results/week4/regression/week3_independent_check.txt", "Week 3 independent Python check", AI),
    ("W4-E18", "R09", "results/week4/regression/console_hand_traces.txt", "Console hand traces A-E, final build", AI),
    ("W4-E19", "R09", "results/week4/regression/expected_hand_traces_8cde18d.txt", "Console hand traces A-E from the submitted Week 3 commit", AI),
    ("W4-E20", "R01-R05", "results/week4/regression/console_smoke.txt", "Console smoke test: configure, insert, query, visualize, statistics, reset", AI),
    ("W4-E21", "R14-R16", "results/week4/experiment_audit.txt", "Recomputation of all Week 2 and Week 3 experiment numbers from the CSV files", AI),
    ("W4-E22", "R33", "results/week4/static_analysis.txt", "GCC -fanalyzer and clang-tidy output", AI),
    ("W4-E23", "R28", "docs/week4/Windows_Verification.md", "Windows status (DONE for Nhan), script review, results of the verified run", AI),
    ("W4-E24", "R26", "docs/week4/Hours_Log.csv", "Week 4 hours log (only the students add rows; header only on 2026-12-26)", "students"),
    ("W4-E25", "R26", "docs/week4/Hours_Summary.md", "Checked summary of the hours log", AI + " (tools/summarize_hours.py)"),
    ("W4-E26", "R30", "docs/Final_Report.pdf", "Final integrated report (PDF)", AI),
    ("W4-E27", "R30", "docs/Week4_Report.pdf", "Week 4 report (PDF)", AI),
    ("W4-E28", "all", "docs/week4/Requirement_Traceability_Matrix.md", "Requirement traceability matrix", AI),
    ("W4-E29", "R27-R28, R26", "docs/week4/Lecturer_Feedback_Response.md", "Response to the three Week 3 lecturer comments", AI),
    ("W4-E30", "R31", "docs/AI_Usage_Log.md", "AI usage log, entries 1 to 32", AI),
    ("W4-E31", "R31", "AI_DECLARATION_WEEK4.md", "AI declaration for the Week 4 form", AI),
    ("W4-E32", "R32", "docs/week4/Final_Demo_Guide.md", "Demo script with checked examples", AI),
    ("W4-E33", "R24", "data/real/SHA256SUMS.txt", "SHA-256 of the word list, license and README", AI + " (Week 3)"),
    ("W4-E34", "R27", "docs/week3/Evidence_Index.md", "Week 3 index with W3-03 corrected", AI),
    ("W4-E35", "R28", "results/week4/windows/nhan/run_20261226_221753/SHA256SUMS.txt", "Nhan's Windows run 2026-12-26 22:17:53: SHA-256 of all 14 files of the run folder", "Nhan (script run on his computer)"),
    ("W4-E36", "R28", "results/week4/windows/nhan/run_20261226_221753/console_output.txt", "Nhan's Windows run: full console log (build, 81/81 tests, experiments, CSV comparison, ALL CHECKS PASSED)", "Nhan (script run on his computer)"),
    ("W4-E37", "R28", "results/week4/windows/nhan/run_20261226_221753/environment.txt", "Nhan's Windows run: OS, compiler, git commit, clean tree, time zone", "Nhan (script run on his computer)"),
    ("W4-E38", "R28", "results/week4/windows/verification_nhan_run_20261226_221753.txt", "Claude's check of Nhan's folder on Linux: sha256sum -c 14/14 and verifier 0 failed checks", AI),
    ("W4-E39", "R26", "docs/week4/Hours_Confirmation.md", "Confirmed Week 4 hours (15 h + 15 h) separated from the time-stamped part", AI + " (from the students' confirmation)"),
    ("W4-E40", "R26", "docs/week4/Individual_Contribution_Nhan.md", "Nhan's Week 4 activities, each marked confirmed or with technical evidence", AI + " (from Nhan's confirmation)"),
    ("W4-E41", "R26", "docs/week4/Individual_Contribution_Luan.md", "Luan's Week 4 activities (team confirmation; no technical evidence)", AI + " (from the team's confirmation)"),
    ("W4-E42", "R26", "docs/week4/Student_Work_Confirmation.md", "Record of the students' confirmations of 2026-12-26 and 2026-12-27", AI),
]


def main():
    rows = []
    for eid, req, path, desc, who in ENTRIES:
        if not os.path.isfile(path):
            print("missing: " + path)
            return 1
        sha = hashlib.sha256(open(path, "rb").read()).hexdigest()
        rows.append("| %s | %s | %s | %s | %s | %s | %s | VERIFIED |" % (eid, req, path, desc, who, D, sha))
    windows = os.path.join("results", "week4", "windows")
    found = sorted(r for r, _, f in os.walk(windows) if "SHA256SUMS.txt" in f) if os.path.isdir(windows) else []
    lines = ["# Week 4 Evidence Index", "",
             "Generated by tools/make_week4_evidence_index.py on %s. Every file below exists and its SHA-256 was computed from the file at generation time. Requirement IDs refer to docs/week4/Requirement_Traceability_Matrix.md. Linux evidence was produced by Claude (AI) in its cloud workspace; Windows evidence comes only from the students' runs." % D, "",
             "Commit: the files are committed on branch week4; the commit that contains them is shown by git log -- <file>.", "",
             "| Evidence ID | Requirement | File | Description | Created by | Date | SHA-256 | Status |",
             "|---|---|---|---|---|---|---|---|"] + rows + ["", "## Windows evidence (W4-R02)", ""]
    if found:
        for r in found:
            lines.append("- %s (SHA256SUMS.txt inside; check with tools/verify_week4_windows_evidence.py)" % r.replace(os.sep, "/"))
    else:
        lines.append("- None received yet: PENDING STUDENT ACTION. Expected in results/week4/windows/nhan/run_<date>_<time>/ (and optionally luan/).")
    lines += ["", "## Earlier evidence (unchanged)", "",
              "- Week 1: docs/evidence/ (SHA256SUMS.txt in windows/ and handwritten/), results/week1_*.txt.",
              "- Week 2: docs/week2/Evidence_Index.md, results/week2/SHA256SUMS.txt, docs/week2/evidence/SHA256SUMS.txt.",
              "- Week 3: docs/week3/Evidence_Index.md (W3-03 corrected in Week 4), results/week3/SHA256SUMS.txt.",
              "", "Check: sha256sum <file> must equal the value in the table. SHA256SUMS.txt files: cd <folder> && sha256sum -c SHA256SUMS.txt."]
    with open(OUT, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print("entries: %d, windows folders: %d" % (len(rows), len(found)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
