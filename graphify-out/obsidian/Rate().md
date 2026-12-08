---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Rate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:26](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:26)

```powershell
# For "a second": what comes out when every part gets the same number.
function Rate($values) { 1 / (Average ($values | ForEach-Object { 1 / $_ })) }
```
<!-- context:end -->

## Connections
- [[Average()]] - `calls` [EXTRACTED]
- [[Measure-Gpu()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257