---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Get-Lead()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:42](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:42)

```powershell
# How much faster this processor is than the one it is compared with: 1 is the same.
function Get-Lead($now, $then) { [Math]::Sqrt(($then.one / $now.one) * ($then.all / $now.all)) }
```
<!-- context:end -->

## Connections
- [[Limit-Processor()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257