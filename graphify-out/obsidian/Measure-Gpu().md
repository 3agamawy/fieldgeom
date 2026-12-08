---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Measure-Gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:79](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:79)

```powershell
# ------------------------------------------------------------------------------------- the jobs
function Measure-Gpu {
  $designs = Get-ChildItem "$here\parts\*.shape.json" | ForEach-Object { $_.FullName }
  $solids = Get-ChildItem "$here\parts\*.step" | ForEach-Object { $_.FullName }
  $rows = @(& $race - 8 @designs @solids | ForEach-Object {
      $row = $_ | ConvertFrom-Json
      Write-Host ("  {0}" -f $row.name)
      $row
    })
  if ($rows.Count -ne 20 -or @($rows | Where-Object { -not $_.gpu }).Count -gt 0) {
    throw 'The GPU was not used. It has to be an NVIDIA GPU with an up-to-date driver.'
  }
  $fields = @($rows | Where-Object { $_.name -like '*.shape' })
  $steps = @($rows | Where-Object { $_.name -notlike '*.shape' })
  Say '  8,000 simulated toolpaths on two parts'
  $text = & $sims --runs 8000 "$here\parts\milled_part.step" "$here\parts\rounded_pocket.step"
  $found = @($text | Select-String 'card\(s\)\s+([\d.]+) simulations/s\s+([\d.]+) million.*different scores (\d+)')
  if ($found.Count -ne 2) { throw "The simulations did not run: $($text -join ' ')" }
  $wrong = 0
  foreach ($f in $found) { $wrong += [int]$f.Matches[0].Groups[3].Value }
  foreach ($r in $rows) { $wrong += $r.points - $r.sure }
  [ordered]@{
    simulations  = Average ($found | ForEach-Object { [double]::Parse($_.Matches[0].Groups[1].Value, $invariant) })
    million      = 1000 * (Average ($rows | ForEach-Object { $_.ask_gpu_100x }))
    few          = 1000 * (Average ($rows | ForEach-Object { $_.ask_gpu }))
    ready_field  = 1000 * (Average ($fields | ForEach-Object { $_.open + $_.prepare }))
    ready_step   = 1000 * (Average ($steps | ForEach-Object { $_.open + $_.prepare }))
    picture      = 1000 * (Average ($rows | ForEach-Object { $_.draw_gpu }))
    wrong        = $wrong
  }
}
```
<!-- context:end -->

## Connections
- [[Average()]] - `calls` [EXTRACTED]
- [[Say()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257