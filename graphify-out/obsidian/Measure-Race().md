---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Measure-Race()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:102](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:102)

```powershell
function Measure-Race($program, $designs, $what) {
  Say "  $what" White
  $rows = @(& $program - 8 @designs | ForEach-Object {
      $row = $_ | ConvertFrom-Json
      Write-Host ("    {0}" -f ($row.name -replace '\.shape$', ''))
      $row
    })
  if ($rows.Count -ne $designs.Count -or @($rows | Where-Object { -not $_.gpu }).Count -gt 0) {
    throw 'The GPU was not used. It has to be an NVIDIA GPU with an up-to-date driver.'
  }
  $rows
}
```
<!-- context:end -->

## Connections
- [[Measure-Gpu()]] - `calls` [EXTRACTED]
- [[Say()_1]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257