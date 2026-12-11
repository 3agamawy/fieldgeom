---
source_file: "tools/fetch_test_corpora.ps1"
type: "code"
community: "Community 370"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
---

# Get-Sha256()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_test_corpora.ps1]] · [tools/fetch_test_corpora.ps1:84](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_test_corpora.ps1:84)

```powershell
function Get-Sha256([byte[]]$Bytes) {
  return [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($Bytes)).ToLowerInvariant()
}
```
<!-- context:end -->

## Connections
- [[fetch_test_corpora.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370