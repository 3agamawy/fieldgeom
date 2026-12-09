---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Measure-Gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:114](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:114)

```powershell
function Measure-Gpu {
  $designs = @(Get-ChildItem "$here\parts\*.shape.json" | ForEach-Object { $_.FullName })
  $state = @{ watch = $null; busy = @() }
  $rows = @()
  try {
    & $sims --gpu $Seconds --runs 1000 @designs | ForEach-Object {
      if ($_ -match '^# (.*)') {
        $words = $Matches[1]
        if ($state.watch) { $state.busy += , (Stop-Watch $state.watch); $state.watch = $null }
        if ($words -match '^GPU ONLY, ') {
          $state.watch = Start-Watch
          Say "  $words, about $([Math]::Ceiling($Seconds * $designs.Count)) seconds. The GPU should be near 100% now." Green
        } else { Say "  $words" White }
      } elseif ($_ -match '^\{') {
        $row = $_ | ConvertFrom-Json
        Write-Host ("    {0}" -f $row.name)
        $rows += $row
      }
    }
  } finally { if ($state.watch) { Stop-Watch $state.watch | Out-Null } }
  if ($rows.Count -ne $designs.Count) { throw 'The simulations did not run to the end.' }
  $old = Measure-Race $oldRace $designs 'Distances and pictures, old method'
  $new = Measure-Race $race $designs 'Distances and pictures, new method'
  $wrong = 0
  foreach ($r in $rows) { $wrong += $r.wrong }
  foreach ($r in @($old) + @($new)) { $wrong += $r.points - $r.sure }
  $some = @($rows | Where-Object { $_.versions_old -gt 0 })
  [ordered]@{
    gpu_old      = Rate ($rows | ForEach-Object { $_.gpu_old })
    gpu_new      = Rate ($rows | ForEach-Object { $_.gpu_new })
    all_old      = Rate ($rows | ForEach-Object { $_.all_old })
    all_new      = Rate ($rows | ForEach-Object { $_.all_new })
    versions_old = Rate ($some | ForEach-Object { $_.versions_old })
    versions_new = Rate ($some | ForEach-Object { $_.versions_new })
    ready_old    = 1000 * (Average ($old | ForEach-Object { $_.open + $_.prepare }))
    ready_new    = 1000 * (Average ($new | ForEach-Object { $_.open + $_.prepare }))
    exact_old    = 1000 * (Average ($old | ForEach-Object { $_.open + $_.prepare + $_.ask_gpu }))
    exact_new    = 1000 * (Average ($new | ForEach-Object { $_.both_gpu }))
    quick_new    = 1000 * (Average ($new | ForEach-Object { $_.alone_gpu }))
    million_old  = 1000 * (Average ($old | ForEach-Object { $_.ask_gpu_100x }))
    million_new  = 1000 * (Average ($new | ForEach-Object { $_.ask_gpu_100x }))
    picture_old  = 1000 * (Average ($old | ForEach-Object { $_.draw_gpu }))
    picture_new  = 1000 * (Average ($new | ForEach-Object { $_.draw_gpu }))
    busy_old     = $state.busy[0]
    busy_new     = $state.busy[1]
    unsure       = 100 * (Average ($rows | ForEach-Object { $_.unsure / $_.places }))
    wrong        = $wrong
    parts        = $rows
  }
}
```
<!-- context:end -->

## Connections
- [[Average()]] - `calls` [EXTRACTED]
- [[Measure-Race()]] - `calls` [EXTRACTED]
- [[Rate()]] - `calls` [EXTRACTED]
- [[Say()_1]] - `calls` [EXTRACTED]
- [[Start-Watch()]] - `calls` [EXTRACTED]
- [[Stop-Watch()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257