---
source_file: "tools/build.ps1"
type: "code"
community: "Brief, Phases and Plan"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Import-MsvcEnvironment()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[build.ps1]] · [tools/build.ps1:41](vscode://file/C:/Users/3agamawy/fieldgeom/tools/build.ps1:41)

```powershell
function Import-MsvcEnvironment {
  if (Get-Command cl.exe -ErrorAction SilentlyContinue) { return }  # already a developer shell
  $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
  if (-not (Test-Path $vswhere)) {
    throw 'vswhere.exe not found. Install Visual Studio Build Tools 2022 with the C++ workload.'
  }
  $vs = & $vswhere -latest -products * `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
  if (-not $vs) { throw 'No Visual Studio installation with the C++ tools was found.' }
  $vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'
  $lines = & cmd.exe /d /c "call `"$vcvars`" >nul 2>&1 && set"
  if ($LASTEXITCODE -ne 0) { throw "vcvars64.bat failed: $vcvars" }
  foreach ($line in $lines) {
    if ($line -match '^([^=]+)=(.*)$') {
      Set-Item -Path "Env:$($Matches[1])" -Value $Matches[2]
    }
  }
  if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
    throw 'The compiler environment was loaded but cl.exe is still not on PATH.'
  }
}
```
<!-- context:end -->

## Connections
- [[build.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan