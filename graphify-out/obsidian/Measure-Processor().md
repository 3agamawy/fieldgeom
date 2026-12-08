---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Measure-Processor()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:36](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:36)

```powershell
function Measure-Processor {
  $text = & $oldRace --processor 8 "$here\parts\milled_part.shape.json" "$here\parts\milled_part.step"
  if ($LASTEXITCODE -ne 0) { throw 'The test program does not run on this computer.' }
  $text | ConvertFrom-Json
}
```
<!-- context:end -->

## Connections
- [[Limit-Processor()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257