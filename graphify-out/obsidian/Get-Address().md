---
source_file: "tools/fetch_test_corpora.ps1"
type: "code"
community: "Community 370"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
---

# Get-Address()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_test_corpora.ps1]] · [tools/fetch_test_corpora.ps1:106](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_test_corpora.ps1:106)

```powershell
function Get-Address([string]$Base, [string]$Path) {
  return $Base + '/' + (($Path -split '/' | ForEach-Object { [uri]::EscapeDataString($_) }) -join '/')
}
```
<!-- context:end -->

## Connections
- [[fetch_test_corpora.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370