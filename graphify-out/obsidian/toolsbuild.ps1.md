---
source_file: "tools/build.ps1"
type: "code"
community: "Community 36"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_36
---

# tools/build.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/build.ps1](vscode://file/C:/Users/3agamawy/fieldgeom/tools/build.ps1) · 149 lines

Recent commits:

- 2026-12-11 · `d71bac599` · Tests: a quick tier that leaves out the slow tests
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card
- 2026-12-05 · `c54d192e8` · tools: build.ps1 can run only the tests that match a pattern
- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources
- 2026-12-03 · `f643d8ee6` · Build M0: CMake skeleton, test runner and empty benchmark harness

> [!abstract]- Full source (149 lines)
> ```powershell
> <#
> .SYNOPSIS
>   Configure, build and test fieldgeom on Windows.
>
> .DESCRIPTION
>   Finds Visual Studio (or Build Tools) with vswhere, loads the 64-bit compiler environment into
>   this process only, then runs CMake, the build and the tests. Nothing on the machine is changed.
>
> .PARAMETER Preset
>   CMake preset: 'default' (MSVC) or 'clang-cl'.
>
> .PARAMETER Bench
>   Also run the benchmark harness and write its JSON document to bench-results/.
>
> .PARAMETER Format
>   Also check that every C++ source file matches .clang-format.
>
> .PARAMETER FixFormat
>   Rewrite every C++ source file to match .clang-format before building.
>
> .PARAMETER Clean
>   Delete this preset's build directory first.
> .PARAMETER Only
>   Run only the tests whose names match this pattern (a ctest -R pattern), for a quick look while
>   developing. Without it every test runs.
>
> .PARAMETER Quick
>   Run every test but the slow ones listed in tests/slow_tests.txt, for a look after each change
>   while developing. A full run, without this switch, stays the rule before a commit, with both
>   compilers.
> #>
> [CmdletBinding()]
> param(
>   [ValidateSet('default', 'clang-cl')]
>   [string]$Preset = 'default',
>   [switch]$Bench,
>   [switch]$Format,
>   [switch]$FixFormat,
>   [switch]$Clean,
>   [string]$Only = '',
>   [switch]$Quick
> )
>
> $ErrorActionPreference = 'Stop'
> $root = Split-Path -Parent $PSScriptRoot
>
> function Import-MsvcEnvironment {
>   if (Get-Command cl.exe -ErrorAction SilentlyContinue) { return }  # already a developer shell
>   $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
>   if (-not (Test-Path $vswhere)) {
>     throw 'vswhere.exe not found. Install Visual Studio Build Tools 2022 with the C++ workload.'
>   }
>   $vs = & $vswhere -latest -products * `
>     -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
>   if (-not $vs) { throw 'No Visual Studio installation with the C++ tools was found.' }
>   $vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'
>   $lines = & cmd.exe /d /c "call `"$vcvars`" >nul 2>&1 && set"
>   if ($LASTEXITCODE -ne 0) { throw "vcvars64.bat failed: $vcvars" }
>   foreach ($line in $lines) {
>     if ($line -match '^([^=]+)=(.*)$') {
>       Set-Item -Path "Env:$($Matches[1])" -Value $Matches[2]
>     }
>   }
>   if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
>     throw 'The compiler environment was loaded but cl.exe is still not on PATH.'
>   }
> }
>
> function Invoke-Step([string]$Name, [scriptblock]$Body) {
>   Write-Host "== $Name"
>   & $Body
>   if ($LASTEXITCODE -ne 0) { throw "$Name failed with exit code $LASTEXITCODE" }
> }
>
> Import-MsvcEnvironment
> # GoogleTest enables the C language, so both compilers are pinned. The clang-cl preset names its
> # compilers itself.
> if ($Preset -eq 'default') {
>   $env:CC = 'cl'
>   $env:CXX = 'cl'
> }
> else {
>   Remove-Item Env:CC, Env:CXX -ErrorAction SilentlyContinue
> }
>
> # The graphics card part needs a CUDA 12 toolkit. Without one the build goes on and leaves it out
> # (docs/ENVIRONMENT.md).
> if (-not $env:FG_CUDA_ROOT -and (Test-Path 'D:\cuda-12.6.2\bin\nvcc.exe')) {
>   $env:FG_CUDA_ROOT = 'D:/cuda-12.6.2'
> }
>
> Push-Location $root
> try {
>   $buildDir = Join-Path $root "build\$Preset"
>   if ($Clean -and (Test-Path $buildDir)) {
>     Write-Host "== clean $buildDir"
>     Remove-Item -Recurse -Force $buildDir
>   }
>
>   if ($FixFormat) {
>     $sources = @(git ls-files --cached --others --exclude-standard '*.h' '*.cpp')
>     Invoke-Step "format ($($sources.Count) files)" { clang-format -i $sources }
>   }
>
>   Invoke-Step 'configure' { cmake --preset $Preset }
>   Invoke-Step 'build' { cmake --build --preset $Preset }
>   if ($Quick -and $Only) { throw '-Quick and -Only cannot be used together' }
>   if ($Quick) {
>     # Every test but the slow ones. The list holds names as ctest gives them. A name that takes
>     # values is followed by a space and its value, so a name ends at a space or at the end.
>     $list = Join-Path $root 'tests/slow_tests.txt'
>     $slow = @(Get-Content $list | ForEach-Object { $_.Trim() } | Where-Object { $_ -and -not $_.StartsWith('#') })
>     if ($slow.Count -eq 0) { throw "quick tier: no test is listed in $list" }
>     $known = @(ctest --preset $Preset -N) -join "`n"
>     $gone = @($slow | Where-Object { $known -notmatch ('(?m)#\d+: ' + [regex]::Escape($_) + '( |\r?$)') })
>     if ($gone.Count -gt 0) { throw "quick tier: tests/slow_tests.txt names tests that no longer exist: $($gone -join ', ')" }
>     $leaveOut = '^(' + (($slow | ForEach-Object { [regex]::Escape($_) }) -join '|') + ')( |$)'
>     Write-Host "quick tier: $($slow.Count) slow tests are left out. A full run is still due before a commit."
>     Invoke-Step 'test (quick tier)' { ctest --preset $Preset -E $leaveOut }
>   } elseif ($Only) {
>     Invoke-Step 'test' { ctest --preset $Preset -R $Only }
>   } else {
>     Invoke-Step 'test' { ctest --preset $Preset }
>   }
>
>   if ($Format) {
>     # Tracked files and new files that are not ignored.
>     $sources = @(git ls-files --cached --others --exclude-standard '*.h' '*.cpp')
>     if ($sources.Count -eq 0) { throw 'format check: no C++ source files were found' }
>     Invoke-Step "format check ($($sources.Count) files)" {
>       clang-format --dry-run --Werror $sources
>     }
>   }
>
>   if ($Bench) {
>     $outDir = Join-Path $root 'bench-results'
>     New-Item -ItemType Directory -Force $outDir | Out-Null
>     $commit = (git rev-parse --short HEAD).Trim()
>     $stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
>     $out = Join-Path $outDir "$stamp-$Preset.json"
>     $exe = Join-Path $buildDir 'bench\fg_bench.exe'
>     Invoke-Step 'benchmarks' { & $exe --commit $commit --out $out }
>   }
>
>   Write-Host "== done ($Preset)"
> }
> finally {
>   Pop-Location
> }
> ```
<!-- context:end -->

## Connections
- [[Building on Windows with toolsbuild.ps1]] - `references` [EXTRACTED]
- [[CLAUDE]] - `references` [EXTRACTED]
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - `references` [EXTRACTED]
- [[Import-MsvcEnvironment()]] - `contains` [EXTRACTED]
- [[Invoke-Step()]] - `contains` [EXTRACTED]
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - `references` [EXTRACTED]
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - `implements` [INFERRED]
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - `rationale_for` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_36