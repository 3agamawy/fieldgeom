---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Stop-Watch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:93](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:93)

```powershell
function Stop-Watch($watch) {
  if ($null -eq $watch) { return $null }
  try { $watch.process.Kill(); $watch.process.WaitForExit() } catch { }
  $busy = @(Get-Content $watch.file | Where-Object { $_ -match '^\s*(\d+)\s*,' } | ForEach-Object { [double]($_ -split ',')[0] })
  Remove-Item $watch.file -ErrorAction SilentlyContinue
  # The first second still shows what was before.
  if ($busy.Count -lt 12) { return $null }
  [Math]::Round((Average $busy[4..($busy.Count - 2)]))
}
```
<!-- context:end -->

## Connections
- [[Average()]] - `calls` [EXTRACTED]
- [[Measure-Gpu()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257