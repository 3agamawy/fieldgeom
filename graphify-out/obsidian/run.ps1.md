---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# run.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [speedtest/run.ps1](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1) · 179 lines

Recent commits:

- 2026-12-07 · `a0760bb4c` · Speed test: compare another GPU with the GTX 1080

Opening comment:

```powershell
# Compares this computer's GPU with the GTX 1080 that fieldgeom is developed on.
# Start it with RUN_SPEED_TEST.bat. Works with the PowerShell that comes with Windows.
#
# To be fair, the processor is slowed down to the speed of the i7-8700K in that computer: the test
# uses 8 processor threads, as there, and a temporary Windows power plan lowers the clock until the
# same two processor jobs take as long as they did there. Your own power plan is put back at the end.
```

> [!abstract]- Full source (179 lines)
> ```powershell
> # Compares this computer's GPU with the GTX 1080 that fieldgeom is developed on.
> # Start it with RUN_SPEED_TEST.bat. Works with the PowerShell that comes with Windows.
> #
> # To be fair, the processor is slowed down to the speed of the i7-8700K in that computer: the test
> # uses 8 processor threads, as there, and a temporary Windows power plan lowers the clock until the
> # same two processor jobs take as long as they did there. Your own power plan is put back at the end.
> param(
>   [string]$SaveAs = '',      # development: write the numbers to this file and compare nothing
>   [double]$Pretend = 0       # development: pretend that the other processor is this much slower
> )
> $ErrorActionPreference = 'Stop'
> $here = $PSScriptRoot
> $race = Join-Path $here 'bin\fg_engine_race.exe'
> $sims = Join-Path $here 'bin\fg_speed_check.exe'
> $kept = Join-Path $env:TEMP 'fieldgeom_power_plan.txt'
> $invariant = [Globalization.CultureInfo]::InvariantCulture
> $env:CUDA_VISIBLE_DEVICES = '0'
>
> function Say($text, $color = 'Gray') { Write-Host $text -ForegroundColor $color }
> function Num($value, $format = '0.##') { ([double]$value).ToString($format, $invariant) }
> function Average($values) { ($values | Measure-Object -Average).Average }
>
> # ------------------------------------------------------------------------- the processor's speed
> function Restore-Plan {
>   if (-not (Test-Path $kept)) { return }
>   $mine, $temporary = Get-Content $kept
>   powercfg /setactive $mine | Out-Null
>   if ($temporary) { powercfg /delete $temporary | Out-Null }
>   Remove-Item $kept
> }
> function Measure-Processor {
>   $text = & $race --processor 8 "$here\parts\milled_part.shape.json" "$here\parts\milled_part.step"
>   if ($LASTEXITCODE -ne 0) { throw 'The test program does not run on this computer.' }
>   $text | ConvertFrom-Json
> }
> # How much faster this processor is than the one it is compared with: 1 is the same.
> function Get-Lead($now, $then) { [Math]::Sqrt(($then.one / $now.one) * ($then.all / $now.all)) }
> function Set-Clock($plan, $percent) {
>   # The second setting is for the fast cores of processors that have two kinds.
>   foreach ($setting in 'bc5038f7-23e0-4960-96da-33abaf5935ec', 'bc5038f7-23e0-4960-96da-33abaf5935ed') {
>     foreach ($source in '/setacvalueindex', '/setdcvalueindex') {
>       powercfg $source $plan '54533251-82be-4824-96c1-47b60b740d00' $setting $percent 2>&1 | Out-Null
>     }
>   }
>   powercfg /setactive $plan | Out-Null
>   Start-Sleep -Milliseconds 800
> }
> function Limit-Processor($then) {
>   $now = Measure-Processor
>   $lead = Get-Lead $now $then
>   Say ("  At full speed this processor is {0} times as fast as the i7-8700K." -f (Num $lead))
>   if ($lead -le 1.05) { return @{ percent = 100; lead = $lead } }
>   $mine = [regex]::Match((powercfg /getactivescheme), '[0-9a-fA-F-]{36}').Value
>   $plan = [regex]::Match((powercfg /duplicatescheme $mine), '[0-9a-fA-F-]{36}').Value
>   if (-not $mine -or -not $plan) {
>     Say '  Windows does not allow a temporary power plan here, so the clock stays as it is.' Yellow
>     return @{ percent = 100; lead = $lead }
>   }
>   Set-Content $kept $mine, $plan
>   powercfg /changename $plan 'fieldgeom speed test (temporary)' | Out-Null
>   $best = @{ percent = 100; lead = $lead }
>   $low = 10; $high = 100
>   for ($i = 0; $i -lt 7 -and $high - $low -gt 1; ++$i) {
>     $percent = [int][Math]::Floor(($low + $high) / 2)
>     Set-Clock $plan $percent
>     $lead = Get-Lead (Measure-Processor) $then
>     Say ("  Clock at most {0}%: {1} times as fast" -f $percent, (Num $lead))
>     if ([Math]::Abs([Math]::Log($lead)) -lt [Math]::Abs([Math]::Log($best.lead))) {
>       $best = @{ percent = $percent; lead = $lead }
>     }
>     if ([Math]::Abs($lead - 1) -lt 0.04) { break }
>     if ($lead -gt 1) { $high = $percent } else { $low = $percent }
>   }
>   Set-Clock $plan $best.percent
>   return $best
> }
>
> # ------------------------------------------------------------------------------------- the jobs
> function Measure-Gpu {
>   $designs = Get-ChildItem "$here\parts\*.shape.json" | ForEach-Object { $_.FullName }
>   $solids = Get-ChildItem "$here\parts\*.step" | ForEach-Object { $_.FullName }
>   $rows = @(& $race - 8 @designs @solids | ForEach-Object {
>       $row = $_ | ConvertFrom-Json
>       Write-Host ("  {0}" -f $row.name)
>       $row
>     })
>   if ($rows.Count -ne 20 -or @($rows | Where-Object { -not $_.gpu }).Count -gt 0) {
>     throw 'The GPU was not used. It has to be an NVIDIA GPU with an up-to-date driver.'
>   }
>   $fields = @($rows | Where-Object { $_.name -like '*.shape' })
>   $steps = @($rows | Where-Object { $_.name -notlike '*.shape' })
>   Say '  8,000 simulated toolpaths on two parts'
>   $text = & $sims --runs 8000 "$here\parts\milled_part.step" "$here\parts\rounded_pocket.step"
>   $found = @($text | Select-String 'card\(s\)\s+([\d.]+) simulations/s\s+([\d.]+) million.*different scores (\d+)')
>   if ($found.Count -ne 2) { throw "The simulations did not run: $($text -join ' ')" }
>   $wrong = 0
>   foreach ($f in $found) { $wrong += [int]$f.Matches[0].Groups[3].Value }
>   foreach ($r in $rows) { $wrong += $r.points - $r.sure }
>   [ordered]@{
>     simulations  = Average ($found | ForEach-Object { [double]::Parse($_.Matches[0].Groups[1].Value, $invariant) })
>     million      = 1000 * (Average ($rows | ForEach-Object { $_.ask_gpu_100x }))
>     few          = 1000 * (Average ($rows | ForEach-Object { $_.ask_gpu }))
>     ready_field  = 1000 * (Average ($fields | ForEach-Object { $_.open + $_.prepare }))
>     ready_step   = 1000 * (Average ($steps | ForEach-Object { $_.open + $_.prepare }))
>     picture      = 1000 * (Average ($rows | ForEach-Object { $_.draw_gpu }))
>     wrong        = $wrong
>   }
> }
>
> # --------------------------------------------------------------------------------------- the test
> $me = Get-Process -Id $PID
> $me.PriorityClass = 'BelowNormal'
> $cpu = @(Get-CimInstance Win32_Processor)[0]
> $threads = [Environment]::ProcessorCount
> if ($threads -gt 8) { $me.ProcessorAffinity = [IntPtr]0xFF }
> $gpu = 'unknown GPU'; $driver = ''
> try {
>   $gpu, $driver = (@(& nvidia-smi --query-gpu=name,driver_version --format=csv,noheader)[0] -split ',').Trim()
> } catch { Say 'nvidia-smi was not found: is the NVIDIA driver installed?' Yellow }
> $gpu = $gpu -replace '^NVIDIA (GeForce )?', ''
>
> Restore-Plan   # left over when the window was closed half way
> try {
>   Say "fieldgeom speed test: $gpu (driver $driver), $($cpu.Name.Trim())" White
>   Say 'It takes a few minutes. Please leave the computer alone until it is done.'
>   Say ''
>   if ($SaveAs) {
>     $processor = Measure-Processor
>     $out = [ordered]@{ gpu = $gpu; driver = $driver; cpu = $cpu.Name.Trim(); processor = $processor; gpu_jobs = Measure-Gpu }
>     $out | ConvertTo-Json -Depth 4 | Set-Content $SaveAs -Encoding Ascii
>     Say "Saved as $SaveAs" Green
>     return
>   }
>   $base = Get-Content "$here\gtx1080.json" -Raw | ConvertFrom-Json
>   if ($Pretend -gt 0) { $base.processor.one *= $Pretend; $base.processor.all *= $Pretend }
>   Say '1. Slowing this processor down to the i7-8700K' White
>   $limit = Limit-Processor $base.processor
>   Say '2. The GPU jobs. The first time, Windows can sit still for a minute here.' White
>   $mine = Measure-Gpu
> } finally { Restore-Plan }
>
> # ------------------------------------------------------------------------------------ the result
> $lines = New-Object Collections.Generic.List[string]
> $lines.Add("fieldgeom speed test, $(Get-Date -Format 'yyyy-MM-dd HH:mm')")
> $lines.Add("This computer: $gpu, driver $driver, $($cpu.Name.Trim())")
> $lines.Add("Compared with: $($base.gpu), $($base.cpu)")
> $lines.Add("Processor: 8 threads, clock at most $($limit.percent)%, then $(Num $limit.lead) times as fast as the i7-8700K (1 is a fair match)")
> $lines.Add('')
> $jobs = @(
>   @('simulations', 'Simulated toolpaths a second (longer bar is better)', $true, '0'),
>   @('million', '1,000,000 distances, ms (shorter is better)', $false, '0.0'),
>   @('few', '10,000 distances, ms (shorter is better)', $false, '0.00'),
>   @('ready_field', 'Get a designed part ready, ms (shorter is better, mostly processor)', $false, '0'),
>   @('ready_step', 'Get a STEP part ready, ms (shorter is better, mostly processor)', $false, '0'),
>   @('picture', 'Make the picture, ms (shorter is better, partly processor)', $false, '0'))
> $wide = [Math]::Max($gpu.Length, $base.gpu.Length)
> foreach ($job in $jobs) {
>   $key, $title, $more, $format = $job
>   $a = [double]$mine[$key]; $b = [double]$base.gpu_jobs.$key
>   $times = if ($more) { $a / $b } else { $b / $a }
>   $word = if ([Math]::Abs([Math]::Log($times)) -lt 0.05) { 'about as fast' } elseif ($times -ge 1) { "$(Num $times '0.0') times as fast" } else { "$(Num (1 / $times) '0.0') times slower" }
>   $lines.Add("$title")
>   foreach ($row in @(@($gpu, $a), @($base.gpu, $b))) {
>     $bar = '#' * [Math]::Max(1, [int](40 * $row[1] / [Math]::Max($a, $b)))
>     $lines.Add(('  {0}  {1} {2}' -f $row[0].PadRight($wide), $bar, (Num $row[1] $format)))
>   }
>   $lines.Add("  -> the $gpu is $word")
>   $lines.Add('')
> }
> $lines.Add("Wrong or unsure answers: $($mine.wrong)")
> Say ''
> $lines | ForEach-Object { Write-Host $_ }
> $name = "$here\results\$(($gpu -replace '[^A-Za-z0-9]+', '_').Trim('_'))_$(Get-Date -Format 'yyyyMMdd_HHmm')"
> New-Item -ItemType Directory -Force "$here\results" | Out-Null
> $lines | Set-Content "$name.txt" -Encoding Ascii
> [ordered]@{ gpu = $gpu; driver = $driver; cpu = $cpu.Name.Trim(); clock_percent = $limit.percent; processor_lead = $limit.lead; gpu_jobs = $mine } |
>   ConvertTo-Json -Depth 4 | Set-Content "$name.json" -Encoding Ascii
> Say ''
> Say "Saved as $name.txt" Green
> ```
<!-- context:end -->

## Connections
- [[Average()]] - `contains` [EXTRACTED]
- [[Get-Lead()]] - `contains` [EXTRACTED]
- [[Limit-Processor()]] - `contains` [EXTRACTED]
- [[Measure-Gpu()]] - `contains` [EXTRACTED]
- [[Measure-Processor()]] - `contains` [EXTRACTED]
- [[Num()_1]] - `contains` [EXTRACTED]
- [[Restore-Plan()]] - `contains` [EXTRACTED]
- [[Say()]] - `contains` [EXTRACTED]
- [[Set-Clock()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257