---
source_file: "tools/build.ps1"
type: "code"
community: "Community 36"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_36
---

# Invoke-Step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[toolsbuild.ps1]] · [tools/build.ps1:69](vscode://file/C:/Users/3agamawy/fieldgeom/tools/build.ps1:69)

```powershell
function Invoke-Step([string]$Name, [scriptblock]$Body) {
  Write-Host "== $Name"
  & $Body
  if ($LASTEXITCODE -ne 0) { throw "$Name failed with exit code $LASTEXITCODE" }
}
```
<!-- context:end -->

## Connections
- [[toolsbuild.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_36