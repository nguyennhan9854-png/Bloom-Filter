# run_week3_windows.ps1
# Week 3 on Windows in one step: build with g++, run all tests (81) and the real-data experiments
# (data\real\words_alpha.txt, 50,000 + 50,000 words per seed), save the logs, check the CSV files and
# compare them with the Linux results in results/week3. Exit code 0 only if every required check passes.
# Usage (from any folder):  powershell -ExecutionPolicy Bypass -File tools\run_week3_windows.ps1
# Written by Claude (AI). Output: results\week3\windows\ (the Week 2 results are not touched)
# Week 4: -OutDir and -BuildDir let tools\collect_week4_windows_evidence.ps1 keep each student's run apart.
param(
    [string]$OutDir = "",
    [string]$BuildDir = ""
)

$ErrorActionPreference = "Continue" # g++ writes warnings to stderr; "Stop" would abort on them
$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root
$Out = if ($OutDir) { $OutDir } else { Join-Path $Root "results\week3\windows" }
$Build = if ($BuildDir) { $BuildDir } else { Join-Path $Root "build-week3-windows" }
New-Item -ItemType Directory -Force -Path $Out | Out-Null
Get-ChildItem -Path $Out -File -ErrorAction SilentlyContinue | Remove-Item -Force # no stale results from an older run
New-Item -ItemType Directory -Force -Path $Build | Out-Null
$Failures = 0

function Write-Step($Text) {
    Write-Host ""
    Write-Host "== $Text" -ForegroundColor Cyan
}

# 1. Find g++ (adds MSYS2 UCRT64 to PATH for this window only if needed)
Write-Step "Checking g++"
if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    $Candidates = @("C:\msys64\ucrt64\bin", "C:\msys64\mingw64\bin")
    foreach ($Dir in $Candidates) {
        if (Test-Path (Join-Path $Dir "g++.exe")) {
            $env:Path = "$Dir;$env:Path"
            Write-Host "Added $Dir to PATH for this window only."
            break
        }
    }
}
if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    Write-Host "g++ was not found. Install MSYS2 UCRT64 or add g++ to PATH." -ForegroundColor Red
    exit 1
}
$Version = (& g++ --version | Select-Object -First 1)
Write-Host $Version
@(
    $Version,
    "OS: " + (Get-CimInstance Win32_OperatingSystem).Caption + " " + (Get-CimInstance Win32_OperatingSystem).Version,
    "Date: " + (Get-Date -Format "yyyy-MM-dd HH:mm")
) | Out-File -Encoding utf8 (Join-Path $Out "week3_compiler_version.txt")

# 2. Build (stops at the first failure)
Write-Step "Building (C++17, -O2, warnings on)"
$Flags = @("-std=c++17", "-O2", "-DNDEBUG", "-Wall", "-Wextra", "-Wpedantic", "-Wshadow", "-Iinclude")
$Core = @("src\BloomFilter.cpp", "src\HashFunctions.cpp", "src\DataGenerator.cpp", "src\ExperimentStats.cpp", "src\Experiment.cpp", "src\RealDataset.cpp")
$Targets = @(
    @{ Name = "bloom_tests"; Main = "tests\test_bloom.cpp" },
    @{ Name = "bloom_week3"; Main = "tools\week3_experiments.cpp" },
    @{ Name = "bloom_demo"; Main = "src\main.cpp" }
)
$BuildLog = Join-Path $Out "week3_build_log.txt"
"" | Out-File -Encoding utf8 $BuildLog
foreach ($Target in $Targets) {
    $Exe = Join-Path $Build ($Target.Name + ".exe")
    Write-Host "  $($Target.Name).exe"
    $CompileArgs = $Flags + $Core + @($Target.Main, "-o", $Exe)
    $Messages = & g++ @CompileArgs 2>&1
    $Code = $LASTEXITCODE
    "### $($Target.Name) (exit $Code)" | Out-File -Append -Encoding utf8 $BuildLog
    $Messages | Out-File -Append -Encoding utf8 $BuildLog
    if ($Code -ne 0) {
        Write-Host "Build failed for $($Target.Name). See $BuildLog" -ForegroundColor Red
        exit 1
    }
}
$Warnings = (Select-String -Path $BuildLog -Pattern "warning:" -SimpleMatch | Measure-Object).Count
Write-Host "Build ok, warnings: $Warnings"

# 2b. Real word list: not stored in the repository, so download the pinned file if it is missing
Write-Step "Checking data\real\words_alpha.txt"
$Words = Join-Path $Root "data\real\words_alpha.txt"
$ExpectedHash = ((Get-Content (Join-Path $Root "data\real\SHA256SUMS.txt") | Where-Object { $_ -match "words_alpha.txt" }) -split "\s+")[0]
$HaveWords = (Test-Path $Words) -and ((Get-FileHash -Algorithm SHA256 $Words).Hash.ToLower() -eq $ExpectedHash)
if (-not $HaveWords) {
    $Url = "https://raw.githubusercontent.com/dwyl/english-words/20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c/words_alpha.txt"
    Write-Host "Downloading the pinned word list from $Url"
    try {
        Invoke-WebRequest -UseBasicParsing -Uri $Url -OutFile ($Words + ".part")
        if ((Get-FileHash -Algorithm SHA256 ($Words + ".part")).Hash.ToLower() -eq $ExpectedHash) {
            Move-Item -Force ($Words + ".part") $Words
            $HaveWords = $true
        } else {
            Remove-Item -Force ($Words + ".part")
            Write-Host "Downloaded file has a different SHA-256; not used." -ForegroundColor Red
        }
    } catch {
        Write-Host "Download failed: $($_.Exception.Message)" -ForegroundColor Red
    }
}
if (-not $HaveWords) {
    Write-Host "words_alpha.txt is missing or different. Run: python tools\get_real_dataset.py" -ForegroundColor Red
    exit 1
}
Write-Host "words_alpha.txt present, SHA-256 OK"

# 3. Automated tests
Write-Step "Running bloom_tests"
& (Join-Path $Build "bloom_tests.exe") | Out-File -Encoding utf8 (Join-Path $Out "week3_test_results.txt")
$TestExit = $LASTEXITCODE
Get-Content (Join-Path $Out "week3_test_results.txt") | Select-Object -Last 5 | ForEach-Object { Write-Host $_ }
if ($TestExit -ne 0) {
    Write-Host "Some tests failed." -ForegroundColor Red
}

# 4. Experiments (writes the CSV and TXT files into results\week3\windows)
Write-Step "Running bloom_week3 (real words: 80 runs, hash comparison, benchmark)"
$Timer = [System.Diagnostics.Stopwatch]::StartNew()
& (Join-Path $Build "bloom_week3.exe") $Words $Out | Out-File -Encoding utf8 (Join-Path $Out "week3_run_output.txt")
$ExperimentExit = $LASTEXITCODE
$Timer.Stop()
Write-Host ("Finished in {0:N1} s, exit code {1}" -f $Timer.Elapsed.TotalSeconds, $ExperimentExit)
@(
    "bloom_tests exit code: $TestExit",
    "bloom_week3 exit code: $ExperimentExit",
    "Environment: Windows, $Version, " + (Get-Date -Format "yyyy-MM-dd HH:mm")
) | Out-File -Encoding utf8 (Join-Path $Out "week3_exit_code.txt")

# 5. Required checks: each failed check adds 1 to $Failures. Only timings and storage bytes may differ from Linux.
# The spec keys are not called Count or Keys, because PowerShell reads those as hashtable properties.
Write-Step "Checking tests, CSV files and the Linux comparison"
$Checks = @()
function Add-Check($Ok, $Text) {
    if ($Ok) {
        $script:Checks += "PASS  $Text"
    } else {
        $script:Checks += "FAIL  $Text"
        $script:Failures++
    }
}
$ExpectedTests = 81
$TestFile = Join-Path $Out "week3_test_results.txt"
$TotalLine = Select-String -Path $TestFile -Pattern "Total tests\s*:\s*(\d+)" | Select-Object -First 1
$PassedLine = Select-String -Path $TestFile -Pattern "Passed\s*:\s*(\d+)" | Select-Object -Last 1
$TestTotal = if ($TotalLine) { [int]$TotalLine.Matches[0].Groups[1].Value } else { -1 }
$TestPassed = if ($PassedLine) { [int]$PassedLine.Matches[0].Groups[1].Value } else { -1 }
Add-Check ($TestExit -eq 0) "bloom_tests exit code $TestExit (expected 0)"
Add-Check ($TestTotal -eq $ExpectedTests) "tests run: $TestTotal (expected $ExpectedTests)"
Add-Check ($TestPassed -eq $ExpectedTests) "tests passed: $TestPassed (expected $ExpectedTests)"
Add-Check ($ExperimentExit -eq 0) "bloom_week3 exit code $ExperimentExit (expected 0)"
$Files = @{
    Rows = @{ Name = "week3_experiment_results.csv"; Expected = 80; Idcols = @("id", "seed", "strategy", "m", "k");
        Cols = @("n", "members", "nonmembers", "queries", "tp", "tn", "fp", "fn", "accuracy", "fpr", "fpr_ci_low",
            "fpr_ci_high", "theory_fpr", "fnr", "gap_points", "k_opt", "set_bits", "fill_ratio", "expected_fill",
            "theory_bytes", "member_probes", "nonmember_probes", "actual_probes", "max_probes", "saved_probes", "saved_ratio") };
    Hash = @{ Name = "week3_hash_comparison.csv"; Expected = 20; Idcols = @("label", "seed", "strategy", "m", "k");
        Cols = @("m_is_prime", "n", "fp", "tn", "fpr", "fpr_ci_low", "fpr_ci_high", "theory_fpr", "gap_points",
            "parity_model_fpr", "set_bits", "fill_ratio", "expected_fill", "even_hit_share", "expected_even_share",
            "all_even_items", "repeated_positions") };
    Bench = @{ Name = "week3_benchmark_results.csv"; Expected = 16; Idcols = @("id", "strategy", "m", "k");
        Cols = @("n", "queries", "repeats", "theory_bytes", "saved_ratio") }
}
$Data = @{}
foreach ($Key in @("Rows", "Hash", "Bench")) {
    $Spec = $Files[$Key]
    $Path = Join-Path $Out $Spec.Name
    if (Test-Path $Path) {
        $Data[$Key] = @(Import-Csv $Path)
        Add-Check ($Data[$Key].Count -eq $Spec.Expected) "$($Spec.Name): $($Data[$Key].Count) rows (expected $($Spec.Expected))"
    } else {
        $Data[$Key] = @()
        Add-Check $false "$($Spec.Name) was not written"
    }
}
$BadFn = @($Data["Rows"] | Where-Object { $_.fn -ne "0" }).Count
Add-Check (($Data["Rows"].Count -gt 0) -and ($BadFn -eq 0)) "rows with FN > 0: $BadFn (expected 0)"
$LinuxDir = Join-Path $Root "results\week3"
$LinuxValidation = Join-Path $LinuxDir "week3_dataset_validation.txt"
$HaveLinux = (Test-Path (Join-Path $LinuxDir $Files["Rows"].Name)) -and (Test-Path $LinuxValidation)
if ($HaveLinux) {
    foreach ($Key in @("Rows", "Hash", "Bench")) {
        $Spec = $Files[$Key]
        $LinuxPath = Join-Path $LinuxDir $Spec.Name
        if (-not (Test-Path $LinuxPath)) {
            Add-Check $false "Linux file $($Spec.Name) missing, comparison not possible"
            continue
        }
        $Linux = @(Import-Csv $LinuxPath)
        $Win = $Data[$Key]
        $Same = 0
        $FirstDiff = ""
        for ($i = 0; $i -lt $Linux.Count; $i++) {
            if ($i -ge $Win.Count) {
                break
            }
            $Ok = $true
            foreach ($Col in ($Spec.Idcols + $Spec.Cols)) {
                if ($Win[$i].$Col -ne $Linux[$i].$Col) {
                    $Ok = $false
                    if ($FirstDiff -eq "") {
                        $FirstDiff = " (first difference: row $($i + 1), column $Col)"
                    }
                }
            }
            if ($Ok) {
                $Same++
            }
        }
        $Ok = ($Same -eq $Linux.Count) -and ($Win.Count -eq $Linux.Count)
        Add-Check $Ok "$($Spec.Name): $Same of $($Linux.Count) rows equal to Linux in keys and deterministic columns$FirstDiff"
    }
    $DigestPattern = 'Digest[^:]*:\s*0x[0-9a-fA-F]+\s*$' # only lines with a value, not the note at the end of the file
    $LinuxDigests = @(Select-String -Path $LinuxValidation -Pattern $DigestPattern | ForEach-Object { $_.Line.Trim() })
    $WinValidation = Join-Path $Out "week3_dataset_validation.txt"
    $WindowsDigests = @()
    if (Test-Path $WinValidation) {
        $WindowsDigests = @(Select-String -Path $WinValidation -Pattern $DigestPattern | ForEach-Object { $_.Line.Trim() })
    }
    $DigestSame = ($LinuxDigests.Count -eq 6) -and (($LinuxDigests -join "|") -eq ($WindowsDigests -join "|"))
    Add-Check $DigestSame "dataset digests (word list + 5 splits) equal to Linux: $($WindowsDigests.Count) found, expected 6"
} else {
    $Failures++
    $Checks += "FAIL  Linux results not found in results\week3: comparison NOT done (not counted as a successful comparison)"
}
$Checks += "Not compared (machine dependent): insert_ms, query_ms, total_ms, ns_per_insert, ns_per_query, storage_bytes, filter_object_bytes"
$Checks | Out-File -Encoding utf8 (Join-Path $Out "week3_windows_checks.txt")
$Checks | ForEach-Object { Write-Host $_ }

# 6. Summary
Write-Step "Summary"
Write-Host "Compiler : $Version"
Write-Host "Warnings : $Warnings"
Write-Host "Tests    : $TestPassed of $TestTotal passed, exit code $TestExit"
Write-Host "Suite    : exit code $ExperimentExit"
Write-Host "Results  : $Out"
if ($Failures -eq 0) {
    Write-Host "ALL CHECKS PASSED" -ForegroundColor Green
    exit 0
}
Write-Host "$Failures CHECK(S) FAILED (see week3_windows_checks.txt)" -ForegroundColor Red
exit 1
