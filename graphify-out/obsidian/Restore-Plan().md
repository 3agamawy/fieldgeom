---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Restore-Plan()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:29](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:29)

```powershell
# ------------------------------------------------------------------------- the processor's speed
function Restore-Plan {
  if (-not (Test-Path $kept)) { return }
  $mine, $temporary = Get-Content $kept
  powercfg /setactive $mine | Out-Null
  if ($temporary) { powercfg /delete $temporary | Out-Null }
  Remove-Item $kept
}
```
<!-- context:end -->

## Connections
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257