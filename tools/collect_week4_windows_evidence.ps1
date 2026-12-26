# collect_week4_windows_evidence.ps1
# Week 4 (lecturer request W4-R02): one student runs the full Week 3 check on Windows and keeps a complete,
# hashed evidence folder of that run. Each student and each run gets its own folder, so no run overwrites another.
# Usage (from any folder):
#   powershell -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student nhan
#   powershell -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student luan
# Output: results\week4\windows\<student>\run_<date>_<time>\
#   environment.txt      student, ID, date and time with time zone, git commit, branch, working tree, tools, OS
#   console_output.txt   everything tools\run_week3_windows.ps1 printed
#   exit_code.txt        exit code of run_week3_windows.ps1 (0 = all required checks passed)
#   week3_run\           logs and CSV files written by run_week3_windows.ps1
#   SHA256SUMS.txt       SHA-256 of every file above (same format as sha256sum on Linux)
# The user name and the computer name are not recorded. Written by Claude (AI).
param(
    [Parameter(Mandatory = $true)][ValidateSet("nhan", "luan")][string]$Student
)

$ErrorActionPreference = "Continue"
$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root
$Status = @(& git status --porcelain 2>&1) # before the run folder exists
$People = @{
    nhan = @("Nguyen Trong Nhan", "25110047");
    luan = @("Phan Van Hai Luan", "25110040")
}
$Stamp = Get-Date -Format "yyyyMMdd_HHmmss"
$RunDir = Join-Path $Root "results\week4\windows\$Student\run_$Stamp"
$BuildDir = Join-Path $env:TEMP "bloom_week4_build_${Student}_$Stamp" # outside the repository
New-Item -ItemType Directory -Force -Path $RunDir | Out-Null
$Utf8 = New-Object System.Text.UTF8Encoding($false) # no BOM, so sha256sum -c works on Linux

function Write-Text($Path, $Lines) {
    [System.IO.File]::WriteAllText($Path, (($Lines -join "`n") + "`n"), $Utf8)
}

function Tool-Version($Name, $Arg) {
    if (Get-Command $Name -ErrorAction SilentlyContinue) {
        return ((& $Name $Arg 2>&1 | Select-Object -First 1) -as [string])
    }
    return "not found"
}

if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    foreach ($Dir in @("C:\msys64\ucrt64\bin", "C:\msys64\mingw64\bin")) {
        if (Test-Path (Join-Path $Dir "g++.exe")) {
            $env:Path = "$Dir;$env:Path"
            break
        }
    }
}
$Started = Get-Date
$Os = Get-CimInstance Win32_OperatingSystem
$Info = @( # each line in parentheses: a comma binds before +, which split lines in the first Week 4 run
    "WEEK 4 WINDOWS EVIDENCE",
    ("Student        : " + $People[$Student][0]),
    ("Student ID     : " + $People[$Student][1]),
    ("Started        : " + $Started.ToString("yyyy-MM-dd HH:mm:ss zzz")),
    ("Time zone      : " + (Get-TimeZone).Id),
    ("Git version    : " + (Tool-Version "git" "--version")),
    ("Git commit     : " + ((& git rev-parse HEAD 2>&1) -as [string])),
    ("Git branch     : " + ((& git rev-parse --abbrev-ref HEAD 2>&1) -as [string])),
    ("Working tree   : " + $(if ($Status.Count -eq 0) { "clean" } else { "$($Status.Count) changed or new path(s), listed below" })),
    ("Compiler       : " + (Tool-Version "g++" "--version")),
    ("g++ location   : " + $(if (Get-Command g++ -ErrorAction SilentlyContinue) { (Get-Command g++).Source } else { "not found" })),
    ("OS             : " + $Os.Caption + " " + $Os.Version),
    ("PowerShell     : " + $PSVersionTable.PSVersion.ToString()),
    "Command        : powershell -NoProfile -ExecutionPolicy Bypass -File tools\run_week3_windows.ps1 -OutDir <run folder>\week3_run -BuildDir <temp folder>"
)
if ($Status.Count -gt 0) {
    $Info += "git status --porcelain:"
    $Info += $Status
}
Write-Host "Student $($People[$Student][0]) ($($People[$Student][1])), run folder: $RunDir"
Write-Host "Running tools\run_week3_windows.ps1 (build, 81 tests, 80 experiments, Linux comparison). This takes a few minutes..."
$Inner = Join-Path $Root "tools\run_week3_windows.ps1"
$Output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $Inner -OutDir (Join-Path $RunDir "week3_run") -BuildDir $BuildDir 2>&1
$Code = $LASTEXITCODE
$Finished = Get-Date
$Text = @($Output | ForEach-Object { $_.ToString() })
Write-Text (Join-Path $RunDir "console_output.txt") $Text
$Info += "Finished       : " + $Finished.ToString("yyyy-MM-dd HH:mm:ss zzz")
$Info += "Duration       : " + [int]($Finished - $Started).TotalSeconds + " s"
$Info += "Exit code      : $Code"
Write-Text (Join-Path $RunDir "environment.txt") $Info
Write-Text (Join-Path $RunDir "exit_code.txt") @("run_week3_windows.ps1 exit code: $Code")
Remove-Item -Recurse -Force $BuildDir -ErrorAction SilentlyContinue
$Sums = @()
Get-ChildItem -Path $RunDir -Recurse -File | Where-Object { $_.Name -ne "SHA256SUMS.txt" } | Sort-Object FullName | ForEach-Object {
    $Rel = $_.FullName.Substring($RunDir.Length + 1).Replace("\", "/")
    $Sums += (Get-FileHash -Algorithm SHA256 $_.FullName).Hash.ToLower() + "  " + $Rel
}
Write-Text (Join-Path $RunDir "SHA256SUMS.txt") $Sums
$Text | Select-Object -Last 25 | ForEach-Object { Write-Host $_ }
Write-Host ""
Write-Host "Evidence folder : $RunDir"
Write-Host "Files hashed    : $($Sums.Count) (SHA256SUMS.txt)"
if ($Code -eq 0) {
    Write-Host "RESULT: ALL CHECKS PASSED (exit code 0)" -ForegroundColor Green
} else {
    Write-Host "RESULT: CHECKS FAILED (exit code $Code) - send the folder anyway, it is evidence too" -ForegroundColor Red
}
exit $Code
