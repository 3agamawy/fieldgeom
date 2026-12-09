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

File [speedtest/run.ps1](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1) · 255 lines

Recent commits:

- 2026-12-07 · `f7ad7d347` · Speed test: old method against new, on two GPUs
- 2026-12-07 · `a0760bb4c` · Speed test: compare another GPU with the GTX 1080

Opening comment:

```powershell
# Compares this computer's GPU with the GTX 1080 that fieldgeom is developed on, each with the old
# method (a table of faces and bricks) and the new one (the formula of the design on the GPU).
# Start it with RUN_SPEED_TEST.bat. Works with the PowerShell that comes with Windows.
#
# To be fair, the processor is slowed down to the speed of the i7-8700K in that computer: the test
# uses 8 processor threads, as there, and a temporary Windows power plan lowers the clock until the
# same two processor jobs take as long as they did there. Your own power plan is put back at the end.
```

> [!abstract]- Full source (255 lines)
> ```powershell
> # Compares this computer's GPU with the GTX 1080 that fieldgeom is developed on, each with the old
> # method (a table of faces and bricks) and the new one (the formula of the design on the GPU).
> # Start it with RUN_SPEED_TEST.bat. Works with the PowerShell that comes with Windows.
> #
> # To be fair, the processor is slowed down to the speed of the i7-8700K in that computer: the test
> # uses 8 processor threads, as there, and a temporary Windows power plan lowers the clock until the
> # same two processor jobs take as long as they did there. Your own power plan is put back at the end.
> param(
>   [string]$SaveAs = '',      # development: write the numbers to this file and compare nothing
>   [double]$Pretend = 0,      # development: pretend that the other processor is this much slower
>   [double]$Seconds = 2       # GPU only: for each part and method
> )
> $ErrorActionPreference = 'Stop'
> $here = $PSScriptRoot
> $race = Join-Path $here 'bin\fg_engine_race.exe'
> $oldRace = Join-Path $here 'bin\fg_engine_race_old.exe'   # as it was before the new method
> $sims = Join-Path $here 'bin\fg_design_speed.exe'
> $kept = Join-Path $env:TEMP 'fieldgeom_power_plan.txt'
> $invariant = [Globalization.CultureInfo]::InvariantCulture
> $env:CUDA_VISIBLE_DEVICES = '0'
>
> function Say($text, $color = 'Gray') { Write-Host $text -ForegroundColor $color }
> function Num($value, $format = '0.##') { ([double]$value).ToString($format, $invariant) }
> function Average($values) { ($values | Measure-Object -Average).Average }
> # For "a second": what comes out when every part gets the same number.
> function Rate($values) { 1 / (Average ($values | ForEach-Object { 1 / $_ })) }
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
>   $text = & $oldRace --processor 8 "$here\parts\milled_part.shape.json" "$here\parts\milled_part.step"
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
> # What the driver says about the GPU while something runs.
> function Start-Watch {
>   $file = Join-Path $env:TEMP "fieldgeom_gpu_$PID.txt"
>   try {
>     $p = Start-Process nvidia-smi -ArgumentList '-i 0 --query-gpu=utilization.gpu,power.draw --format=csv,noheader,nounits -lms 250' `
>       -RedirectStandardOutput $file -WindowStyle Hidden -PassThru
>     return @{ process = $p; file = $file }
>   } catch { return $null }
> }
> function Stop-Watch($watch) {
>   if ($null -eq $watch) { return $null }
>   try { $watch.process.Kill(); $watch.process.WaitForExit() } catch { }
>   $busy = @(Get-Content $watch.file | Where-Object { $_ -match '^\s*(\d+)\s*,' } | ForEach-Object { [double]($_ -split ',')[0] })
>   Remove-Item $watch.file -ErrorAction SilentlyContinue
>   # The first second still shows what was before.
>   if ($busy.Count -lt 12) { return $null }
>   [Math]::Round((Average $busy[4..($busy.Count - 2)]))
> }
> function Measure-Race($program, $designs, $what) {
>   Say "  $what" White
>   $rows = @(& $program - 8 @designs | ForEach-Object {
>       $row = $_ | ConvertFrom-Json
>       Write-Host ("    {0}" -f ($row.name -replace '\.shape$', ''))
>       $row
>     })
>   if ($rows.Count -ne $designs.Count -or @($rows | Where-Object { -not $_.gpu }).Count -gt 0) {
>     throw 'The GPU was not used. It has to be an NVIDIA GPU with an up-to-date driver.'
>   }
>   $rows
> }
> function Measure-Gpu {
>   $designs = @(Get-ChildItem "$here\parts\*.shape.json" | ForEach-Object { $_.FullName })
>   $state = @{ watch = $null; busy = @() }
>   $rows = @()
>   try {
>     & $sims --gpu $Seconds --runs 1000 @designs | ForEach-Object {
>       if ($_ -match '^# (.*)') {
>         $words = $Matches[1]
>         if ($state.watch) { $state.busy += , (Stop-Watch $state.watch); $state.watch = $null }
>         if ($words -match '^GPU ONLY, ') {
>           $state.watch = Start-Watch
>           Say "  $words, about $([Math]::Ceiling($Seconds * $designs.Count)) seconds. The GPU should be near 100% now." Green
>         } else { Say "  $words" White }
>       } elseif ($_ -match '^\{') {
>         $row = $_ | ConvertFrom-Json
>         Write-Host ("    {0}" -f $row.name)
>         $rows += $row
>       }
>     }
>   } finally { if ($state.watch) { Stop-Watch $state.watch | Out-Null } }
>   if ($rows.Count -ne $designs.Count) { throw 'The simulations did not run to the end.' }
>   $old = Measure-Race $oldRace $designs 'Distances and pictures, old method'
>   $new = Measure-Race $race $designs 'Distances and pictures, new method'
>   $wrong = 0
>   foreach ($r in $rows) { $wrong += $r.wrong }
>   foreach ($r in @($old) + @($new)) { $wrong += $r.points - $r.sure }
>   $some = @($rows | Where-Object { $_.versions_old -gt 0 })
>   [ordered]@{
>     gpu_old      = Rate ($rows | ForEach-Object { $_.gpu_old })
>     gpu_new      = Rate ($rows | ForEach-Object { $_.gpu_new })
>     all_old      = Rate ($rows | ForEach-Object { $_.all_old })
>     all_new      = Rate ($rows | ForEach-Object { $_.all_new })
>     versions_old = Rate ($some | ForEach-Object { $_.versions_old })
>     versions_new = Rate ($some | ForEach-Object { $_.versions_new })
>     ready_old    = 1000 * (Average ($old | ForEach-Object { $_.open + $_.prepare }))
>     ready_new    = 1000 * (Average ($new | ForEach-Object { $_.open + $_.prepare }))
>     exact_old    = 1000 * (Average ($old | ForEach-Object { $_.open + $_.prepare + $_.ask_gpu }))
>     exact_new    = 1000 * (Average ($new | ForEach-Object { $_.both_gpu }))
>     quick_new    = 1000 * (Average ($new | ForEach-Object { $_.alone_gpu }))
>     million_old  = 1000 * (Average ($old | ForEach-Object { $_.ask_gpu_100x }))
>     million_new  = 1000 * (Average ($new | ForEach-Object { $_.ask_gpu_100x }))
>     picture_old  = 1000 * (Average ($old | ForEach-Object { $_.draw_gpu }))
>     picture_new  = 1000 * (Average ($new | ForEach-Object { $_.draw_gpu }))
>     busy_old     = $state.busy[0]
>     busy_new     = $state.busy[1]
>     unsure       = 100 * (Average ($rows | ForEach-Object { $_.unsure / $_.places }))
>     wrong        = $wrong
>     parts        = $rows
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
>   Say 'It takes about five minutes. Please leave the computer alone until it is done.'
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
>   Say '2. The jobs. The first time, nothing seems to happen for a minute here.' White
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
> $more = 'longer is better'; $less = 'shorter is better'
> $jobs = @(
>   @('gpu', "Simulated toolpaths a second, GPU only ($more)", $true, '0'),
>   @('all', "Simulated toolpaths a second, whole job with the processor's part ($more)", $true, '0'),
>   @('versions', "New versions of a design a second, each with one toolpath ($more, mostly processor)", $true, '0.0'),
>   @('ready', "Get a design ready, ms ($less, mostly processor)", $false, '0.0'),
>   @('exact', "Get a design ready + 10,000 distances, all exact, ms ($less, mostly processor)", $false, '0.0'),
>   @('quick', "The same, new method by the formula alone: about 99% exact, ms ($less)", $false, '0.0'),
>   @('million', "1,000,000 distances, ms ($less)", $false, '0.0'),
>   @('picture', "Make the picture, ms ($less, partly processor)", $false, '0'))
> $then = $base.gpu_jobs
> $wide = [Math]::Max($gpu.Length, $base.gpu.Length)
> function Times($now, $before, $more) {
>   $t = if ($more) { $now / $before } else { $before / $now }
>   if ($t -ge 10) { Num $t '0' } else { Num $t '0.0#' }
> }
> foreach ($job in $jobs) {
>   $key, $title, $more, $format = $job
>   $oldKey = if ($key -eq 'quick') { 'exact_old' } else { "${key}_old" }
>   $a = [double]$then.$oldKey; $b = [double]$then."${key}_new"
>   $c = [double]$mine[$oldKey]; $d = [double]$mine["${key}_new"]
>   $top = ($a, $b, $c, $d | Measure-Object -Maximum).Maximum
>   $lines.Add($title)
>   foreach ($row in @(@($base.gpu, 'old', $a), @($base.gpu, 'new', $b), @($gpu, 'old', $c), @($gpu, 'new', $d))) {
>     $bar = '#' * [Math]::Max(1, [int](40 * $row[2] / $top))
>     $lines.Add(('  {0} {1}  {2} {3}' -f $row[0].PadRight($wide), $row[1], $bar, (Num $row[2] $format)))
>   }
>   $lines.Add("  -> new against old method: $(Times $b $a $more) times as fast on the $($base.gpu), $(Times $d $c $more) times on the $gpu")
>   $lines.Add("  -> $gpu against $($base.gpu): $(Times $c $a $more) times as fast with the old method, $(Times $d $b $more) times with the new one")
>   $lines.Add('')
> }
> $lines.Add('Simulated toolpaths a second, GPU only, part by part')
> $lines.Add(('  {0}{1,14}{2,14}{3,14}{4,14}' -f ''.PadRight(28), "$($base.gpu) old", 'new', "$gpu old", 'new'))
> foreach ($p in $mine.parts) {
>   $q = @($then.parts | Where-Object { $_.name -eq $p.name })[0]
>   $lines.Add(('  {0}{1,14}{2,14}{3,14}{4,14}' -f $p.name.PadRight(28), (Num $q.gpu_old '0'), (Num $q.gpu_new '0'), (Num $p.gpu_old '0'), (Num $p.gpu_new '0')))
> }
> $lines.Add('')
> if ($null -ne $mine.busy_old -and $null -ne $mine.busy_new) {
>   $lines.Add("The $gpu was busy $($mine.busy_old)% (old) and $($mine.busy_new)% (new) of the time in the GPU-only part, says its driver.")
> }
> $lines.Add("Tool places where the new method cannot tell: $(Num $mine.unsure '0.00')%")
> $lines.Add("Wrong answers: $($mine.wrong)")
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
- [[Measure-Race()]] - `contains` [EXTRACTED]
- [[Num()_1]] - `contains` [EXTRACTED]
- [[Rate()]] - `contains` [EXTRACTED]
- [[Restore-Plan()]] - `contains` [EXTRACTED]
- [[Say()_1]] - `contains` [EXTRACTED]
- [[Set-Clock()]] - `contains` [EXTRACTED]
- [[Start-Watch()]] - `contains` [EXTRACTED]
- [[Stop-Watch()]] - `contains` [EXTRACTED]
- [[Times()_4]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257