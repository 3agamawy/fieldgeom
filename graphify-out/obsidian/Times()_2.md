---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Times()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:216](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:216)

```powershell
function Times($now, $before, $more) {
  $t = if ($more) { $now / $before } else { $before / $now }
  if ($t -ge 10) { Num $t '0' } else { Num $t '0.0#' }
}
```
<!-- context:end -->

## Connections
- [[Num()_1]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257