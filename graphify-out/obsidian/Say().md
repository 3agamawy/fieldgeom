---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Say()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:22](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:22)

```powershell
function Say($text, $color = 'Gray') { Write-Host $text -ForegroundColor $color }
```
<!-- context:end -->

## Connections
- [[Limit-Processor()]] - `calls` [EXTRACTED]
- [[Measure-Gpu()]] - `calls` [EXTRACTED]
- [[Measure-Race()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257