---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Limit-Processor()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:53](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:53)

```powershell
function Limit-Processor($then) {
  $now = Measure-Processor
  $lead = Get-Lead $now $then
  Say ("  At full speed this processor is {0} times as fast as the i7-8700K." -f (Num $lead))
  if ($lead -le 1.05) { return @{ percent = 100; lead = $lead } }
  $mine = [regex]::Match((powercfg /getactivescheme), '[0-9a-fA-F-]{36}').Value
  $plan = [regex]::Match((powercfg /duplicatescheme $mine), '[0-9a-fA-F-]{36}').Value
  if (-not $mine -or -not $plan) {
    Say '  Windows does not allow a temporary power plan here, so the clock stays as it is.' Yellow
    return @{ percent = 100; lead = $lead }
  }
  Set-Content $kept $mine, $plan
  powercfg /changename $plan 'fieldgeom speed test (temporary)' | Out-Null
  $best = @{ percent = 100; lead = $lead }
  $low = 10; $high = 100
  for ($i = 0; $i -lt 7 -and $high - $low -gt 1; ++$i) {
    $percent = [int][Math]::Floor(($low + $high) / 2)
    Set-Clock $plan $percent
    $lead = Get-Lead (Measure-Processor) $then
    Say ("  Clock at most {0}%: {1} times as fast" -f $percent, (Num $lead))
    if ([Math]::Abs([Math]::Log($lead)) -lt [Math]::Abs([Math]::Log($best.lead))) {
      $best = @{ percent = $percent; lead = $lead }
    }
    if ([Math]::Abs($lead - 1) -lt 0.04) { break }
    if ($lead -gt 1) { $high = $percent } else { $low = $percent }
  }
  Set-Clock $plan $best.percent
  return $best
}
```
<!-- context:end -->

## Connections
- [[Get-Lead()]] - `calls` [EXTRACTED]
- [[Measure-Processor()]] - `calls` [EXTRACTED]
- [[Num()_1]] - `calls` [EXTRACTED]
- [[Say()_1]] - `calls` [EXTRACTED]
- [[Set-Clock()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257