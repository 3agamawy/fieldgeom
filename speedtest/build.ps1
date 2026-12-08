<#
.SYNOPSIS
  Makes two of the programs in speedtest/bin. The third, fg_engine_race_old.exe, is the same program
  as of commit a0760bb4c, before designs were answered by their formulas, and stays as it is. They need nothing else on the computer they run on,
  except an NVIDIA driver. Only for a computer with the compilers (tools/build.ps1).
#>
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -property installationPath
foreach ($line in (& cmd.exe /d /c "call `"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul 2>&1 && set")) {
  if ($line -match '^([^=]+)=(.*)$') { Set-Item -Path "Env:$($Matches[1])" -Value $Matches[2] }
}
$env:CC = 'cl'; $env:CXX = 'cl'
if (-not $env:FG_CUDA_ROOT -and (Test-Path 'D:\cuda-12.6.2\bin\nvcc.exe')) { $env:FG_CUDA_ROOT = 'D:\cuda-12.6.2' }
cmake -S $root -B "$root/build/speedtest" -G Ninja -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded
if ($LASTEXITCODE -ne 0) { throw 'configure failed' }
cmake --build "$root/build/speedtest" --target fg_engine_race fg_design_speed
if ($LASTEXITCODE -ne 0) { throw 'build failed' }
New-Item -ItemType Directory -Force "$PSScriptRoot/bin" | Out-Null
Copy-Item "$root/build/speedtest/bench/fg_engine_race.exe", "$root/build/speedtest/bench/fg_design_speed.exe" "$PSScriptRoot/bin"
