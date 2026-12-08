---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Num()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:23](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:23)

```powershell
function Num($value, $format = '0.##') { ([double]$value).ToString($format, $invariant) }
```
<!-- context:end -->

## Connections
- [[Limit-Processor()]] - `calls` [EXTRACTED]
- [[Times()_3]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257