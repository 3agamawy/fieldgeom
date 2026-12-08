---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Average()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:24](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:24)

```powershell
function Average($values) { ($values | Measure-Object -Average).Average }
```
<!-- context:end -->

## Connections
- [[Measure-Gpu()]] - `calls` [EXTRACTED]
- [[Rate()]] - `calls` [EXTRACTED]
- [[Stop-Watch()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257