---
source_file: "tools/fetch_test_corpora.ps1"
type: "code"
community: "Community 370"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
---

# Test-Hash()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_test_corpora.ps1]] · [tools/fetch_test_corpora.ps1:80](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_test_corpora.ps1:80)

```powershell
function Test-Hash([string]$Path, [string]$Sha256) {
  return (Test-Path -LiteralPath $Path -PathType Leaf) -and
    ((Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash -eq $Sha256)
}
```
<!-- context:end -->

## Connections
- [[Save-Checked()]] - `calls` [EXTRACTED]
- [[fetch_test_corpora.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370