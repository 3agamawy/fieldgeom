---
source_file: "tools/fetch_test_corpora.ps1"
type: "code"
community: "Community 370"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
---

# Get-LocalPath()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_test_corpora.ps1]] · [tools/fetch_test_corpora.ps1:73](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_test_corpora.ps1:73)

```powershell
function Get-LocalPath([string]$Relative) {
  $name = Split-Path $Relative -Leaf
  if ($Relative.StartsWith('benchcad/') -and $BenchcadHeld -contains $name) {
    return Join-Path $Into 'benchcad/edit-bench/held-invalid' "$name.held"
  }
  return Join-Path $Into $Relative
}
```
<!-- context:end -->

## Connections
- [[fetch_test_corpora.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370