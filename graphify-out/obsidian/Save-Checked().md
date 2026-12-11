---
source_file: "tools/fetch_test_corpora.ps1"
type: "code"
community: "Community 370"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
---

# Save-Checked()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fetch_test_corpora.ps1]] · [tools/fetch_test_corpora.ps1:88](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_test_corpora.ps1:88)

```powershell
# Fetches one address into a file, and keeps the file only if its hash is the wanted one.
function Save-Checked([string]$Address, [string]$Path, [string]$Sha256) {
  New-Item -ItemType Directory -Force (Split-Path $Path) | Out-Null
  $part = "$Path.part"
  try {
    Invoke-WebRequest -Uri $Address -OutFile $part -UserAgent $Agent -MaximumRetryCount 2 -RetryIntervalSec 3 -TimeoutSec 300
  } catch {
    Write-Host "  not fetched: $Address ($($_.Exception.Message))"
    Remove-Item -LiteralPath $part -ErrorAction SilentlyContinue
    return $false
  }
  if (-not (Test-Hash $part $Sha256)) {
    Write-Host "  another file than the one that was measured: $Address"
    Remove-Item -LiteralPath $part
    return $false
  }
  Move-Item -Force -LiteralPath $part -Destination $Path
  return $true
}
```
<!-- context:end -->

## Connections
- [[Test-Hash()]] - `calls` [EXTRACTED]
- [[fetch_test_corpora.ps1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370