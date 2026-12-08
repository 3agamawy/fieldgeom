---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Set-Clock()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:43](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:43)

```powershell
function Set-Clock($plan, $percent) {
  # The second setting is for the fast cores of processors that have two kinds.
  foreach ($setting in 'bc5038f7-23e0-4960-96da-33abaf5935ec', 'bc5038f7-23e0-4960-96da-33abaf5935ed') {
    foreach ($source in '/setacvalueindex', '/setdcvalueindex') {
      powercfg $source $plan '54533251-82be-4824-96c1-47b60b740d00' $setting $percent 2>&1 | Out-Null
    }
  }
  powercfg /setactive $plan | Out-Null
  Start-Sleep -Milliseconds 800
}
```
<!-- context:end -->

## Connections
- [[Limit-Processor()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257