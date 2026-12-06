---
source_file: "tools/build.ps1"
type: "code"
community: "Brief, Phases and Plan"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Invoke-Step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[build.ps1]] · [tools/build.ps1:63](vscode://file/C:/Users/3agamawy/fieldgeom/tools/build.ps1:63)

```powershell
function Invoke-Step([string]$Name, [scriptblock]$Body) {
  Write-Host "== $Name"
  & $Body
  if ($LASTEXITCODE -ne 0) { throw "$Name failed with exit code $LASTEXITCODE" }
}
```
<!-- context:end -->

## Connections
- [[build.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan