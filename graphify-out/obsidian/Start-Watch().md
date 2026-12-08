---
source_file: "speedtest/run.ps1"
type: "code"
community: "Community 257"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_257
---

# Start-Watch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[run.ps1]] · [speedtest/run.ps1:85](vscode://file/C:/Users/3agamawy/fieldgeom/speedtest/run.ps1:85)

```powershell
# ------------------------------------------------------------------------------------- the jobs
# What the driver says about the GPU while something runs.
function Start-Watch {
  $file = Join-Path $env:TEMP "fieldgeom_gpu_$PID.txt"
  try {
    $p = Start-Process nvidia-smi -ArgumentList '-i 0 --query-gpu=utilization.gpu,power.draw --format=csv,noheader,nounits -lms 250' `
      -RedirectStandardOutput $file -WindowStyle Hidden -PassThru
    return @{ process = $p; file = $file }
  } catch { return $null }
}
```
<!-- context:end -->

## Connections
- [[Measure-Gpu()]] - `calls` [EXTRACTED]
- [[run.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_257