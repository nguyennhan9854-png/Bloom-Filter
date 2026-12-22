# run_week2_windows.ps1
# Week 2 on Windows in one step: build with g++, run all tests and the 50,000 + 50,000 experiments,
# save the logs, check the CSV files and compare them with the Linux results in results/week2.
# Usage (from any folder):  powershell -ExecutionPolicy Bypass -File tools\run_week2_windows.ps1
# Written by Claude (AI). Output: results\week2\windows\

$ErrorActionPreference = "Continue" # g++ writes warnings to stderr; "Stop" would abort on them
$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root
$Out = Join-Path $Root "results\week2\windows"
$Build = Join-Path $Root "build-week2-windows"
New-Item -ItemType Directory -Force -Path $Out | Out-Null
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
) | Out-File -Encoding utf8 (Join-Path $Out "week2_compiler_version.txt")

# 2. Build (stops at the first failure)
Write-Step "Building (C++17, -O2, warnings on)"
$Flags = @("-std=c++17", "-O2", "-DNDEBUG", "-Wall", "-Wextra", "-Wpedantic", "-Wshadow", "-Iinclude")
$Core = @("src\BloomFilter.cpp", "src\HashFunctions.cpp", "src\DataGenerator.cpp", "src\ExperimentStats.cpp", "src\Experiment.cpp", "src\RealDataset.cpp")
$Targets = @(
    @{ Name = "bloom_tests"; Main = "tests\test_bloom.cpp" },
    @{ Name = "bloom_week2"; Main = "tools\week2_experiments.cpp" },
    @{ Name = "bloom_demo"; Main = "src\main.cpp" }
)
$BuildLog = Join-Path $Out "week2_build_log.txt"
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

# 3. Automated tests
Write-Step "Running bloom_tests"
& (Join-Path $Build "bloom_tests.exe") | Out-File -Encoding utf8 (Join-Path $Out "week2_test_results.txt")
$TestExit = $LASTEXITCODE
Get-Content (Join-Path $Out "week2_test_results.txt") | Select-Object -Last 5 | ForEach-Object { Write-Host $_ }
if ($TestExit -ne 0) {
    $Failures++
    Write-Host "Some tests failed." -ForegroundColor Red
}

# 4. Experiments (writes the CSV and TXT files into results\week2\windows)
Write-Step "Running bloom_week2 (80 runs, hash comparison, benchmark)"
$Timer = [System.Diagnostics.Stopwatch]::StartNew()
& (Join-Path $Build "bloom_week2.exe") $Out | Out-File -Encoding utf8 (Join-Path $Out "week2_run_output.txt")
$ExperimentExit = $LASTEXITCODE
$Timer.Stop()
Write-Host ("Finished in {0:N1} s, exit code {1}" -f $Timer.Elapsed.TotalSeconds, $ExperimentExit)
if ($ExperimentExit -ne 0) {
    $Failures++
}
@(
    "bloom_tests exit code: $TestExit",
    "bloom_week2 exit code: $ExperimentExit",
    "Environment: Windows, $Version, " + (Get-Date -Format "yyyy-MM-dd HH:mm")
) | Out-File -Encoding utf8 (Join-Path $Out "week2_exit_code.txt")

# 5. CSV checks and comparison with the Linux results
Write-Step "Checking the CSV files"
$Rows = Import-Csv (Join-Path $Out "week2_experiment_results.csv")
$Hash = Import-Csv (Join-Path $Out "week2_hash_comparison.csv")
$Bench = Import-Csv (Join-Path $Out "week2_benchmark_results.csv")
$Checks = @()
$Checks += "Experiment rows: $($Rows.Count) (expected 80)"
$Checks += "Hash comparison rows: $($Hash.Count) (expected 20)"
$Checks += "Benchmark rows: $($Bench.Count) (expected 16)"
$BadFn = ($Rows | Where-Object { $_.fn -ne "0" } | Measure-Object).Count
$Checks += "Rows with FN > 0: $BadFn (expected 0)"
if ($Rows.Count -ne 80 -or $Hash.Count -ne 20 -or $Bench.Count -ne 16 -or $BadFn -ne 0) {
    $Failures++
}
$LinuxCsv = Join-Path $Root "results\week2\week2_experiment_results.csv"
if (Test-Path $LinuxCsv) {
    $Linux = Import-Csv $LinuxCsv
    $Same = 0
    for ($i = 0; $i -lt [Math]::Min($Rows.Count, $Linux.Count); $i++) {
        $A = $Rows[$i]
        $B = $Linux[$i]
        if ($A.id -eq $B.id -and $A.seed -eq $B.seed -and $A.fp -eq $B.fp -and $A.tn -eq $B.tn -and $A.set_bits -eq $B.set_bits) {
            $Same++
        }
    }
    $Checks += "Rows with the same FP, TN and set bits as the Linux run: $Same of $($Linux.Count)"
    $LinuxDigests = Select-String -Path (Join-Path $Root "results\week2\week2_dataset_validation.txt") -Pattern "Digest" | ForEach-Object { $_.Line.Trim() }
    $WindowsDigests = Select-String -Path (Join-Path $Out "week2_dataset_validation.txt") -Pattern "Digest" | ForEach-Object { $_.Line.Trim() }
    $DigestSame = ($LinuxDigests -join "|") -eq ($WindowsDigests -join "|")
    $Checks += "Dataset digests equal to the Linux run: $DigestSame"
} else {
    $Checks += "Linux results not found; comparison skipped."
}
$Checks | Out-File -Encoding utf8 (Join-Path $Out "week2_windows_checks.txt")
$Checks | ForEach-Object { Write-Host $_ }

# 6. Summary
Write-Step "Summary"
Write-Host "Compiler : $Version"
Write-Host "Warnings : $Warnings"
Write-Host "Tests    : exit code $TestExit"
Write-Host "Suite    : exit code $ExperimentExit"
Write-Host "Results  : $Out"
if ($Failures -eq 0) {
    Write-Host "ALL CHECKS PASSED" -ForegroundColor Green
    exit 0
}
Write-Host "$Failures CHECK GROUP(S) FAILED" -ForegroundColor Red
exit 1
