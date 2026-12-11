---
source_file: "tools/fetch_test_corpora.ps1"
type: "code"
community: "Community 370"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
---

# fetch_test_corpora.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/fetch_test_corpora.ps1](vscode://file/C:/Users/3agamawy/fieldgeom/tools/fetch_test_corpora.ps1) · 172 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

> [!abstract]- Full source (172 lines)
> ```powershell
> <#
> .SYNOPSIS
> Fetches the public STEP test files from their own sources and checks each one against its SHA-256.
>
> .DESCRIPTION
> The measurements in docs/reports ran on public STEP files that are not in this repository. This
> script gets them from where their owners publish them, into samples/ (which is never committed),
> and checks every file against tools/test_corpora.sha256. The repository holds the addresses and
> the hashes only: nothing is redistributed. Read each owner's terms before any other use.
>
>   nist        33 files   NIST PMI test cases. The NIST page states they "can be used without any
>                          restrictions".
>   stepcode     4 files   Test-round files in the STEPcode repository. No terms are stated for
>                          them: local reading tests only.
>   solidcraft  63 files   The STEP test files of SolidCraft, with their notes. MIT OR Apache-2.0,
>                          and 17 of them CC0-1.0 (step-conformance).
>   benchcad 1,496 files   The edit set of BenchCAD, 339 MB. CC BY 4.0. Asked for by name only.
>
> A file that is there with the right hash is not fetched again. A file that arrives with another
> hash is not kept. The exit code is 0 only when every file of the chosen sets is there and matches.
>
> .PARAMETER Sets
> Which sets. Default: nist, stepcode, solidcraft.
>
> .PARAMETER Into
> The folder that holds the sets. Default: samples, beside tools.
>
> .PARAMETER CheckOnly
> Fetch nothing. Check the files that are there.
>
> .EXAMPLE
> pwsh tools/fetch_test_corpora.ps1
> pwsh tools/fetch_test_corpora.ps1 -Sets benchcad
> pwsh tools/fetch_test_corpora.ps1 -Sets nist, stepcode, solidcraft, benchcad -CheckOnly
> #>
> [CmdletBinding()]
> param(
>   [string[]]$Sets = @('nist', 'stepcode', 'solidcraft'),
>   [string]$Into = (Join-Path $PSScriptRoot '..' 'samples'),
>   [switch]$CheckOnly
> )
> $ErrorActionPreference = 'Stop'
> Set-StrictMode -Version Latest
> $ProgressPreference = 'SilentlyContinue'
>
> # Where each set comes from. A commit is named in full, so the address always gives the same bytes.
> $NistArchive = 'https://www.nist.gov/document/nist-pmi-step-files'
> $NistArchiveSha256 = '8fa78429e6d8d9b0d7681d223b6aa9ec98c3772185c55b1a0e3679b21c181911'
> $StepcodeFiles = 'https://raw.githubusercontent.com/stepcode/stepcode/f008245c0294ac9cb8b87d826274c8ad522ea963/data/ap214e3'
> $SolidcraftTests = 'https://raw.githubusercontent.com/tangency-labs/solidcraft/d50cc0f4be1a4fee5620324b20442d300042e208/tests'
> # The rows service gives the data set as it is today: it cannot be asked for an older state. The
> # hashes say whether it is still the one that was measured.
> $BenchcadRows = 'https://datasets-server.huggingface.co/rows?dataset=BenchCAD/BenchCAD&config=edit-bench&split=edit_bench'
> # Three "ground truth" files of BenchCAD are not valid solids. The tests expect them beside the
> # others, under another ending, so that they are not read (docs/OPEN_QUESTIONS.md, A7).
> $BenchcadHeld = @('t5hard_waffle_plate_V_a_gt.step', 'user_nozzle_dim2_gt.step', 'user_venturi_dim1_gt.step')
> $Agent = 'step-corpus-fetch'
>
> $Folder = @{ nist = 'nist'; stepcode = 'stepcode-data'; solidcraft = 'solidcraft'; benchcad = 'benchcad' }
> # "-Sets a,b" arrives as one text when the script is run with pwsh -File.
> $Sets = @($Sets | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
> foreach ($set in $Sets) {
>   if (-not $Folder.ContainsKey($set)) { throw "no set is called '$set' (the sets: nist, stepcode, solidcraft, benchcad)" }
> }
>
> # The manifest: "<sha256>  <path under samples>" on each line.
> $Wanted = [ordered]@{}
> foreach ($line in Get-Content -LiteralPath (Join-Path $PSScriptRoot 'test_corpora.sha256')) {
>   if ($line -match '^([0-9a-f]{64})  (.+)$') { $Wanted[$Matches[2]] = $Matches[1] }
> }
> if ($Wanted.Count -eq 0) { throw 'tools/test_corpora.sha256 holds no hashes' }
>
> function Get-LocalPath([string]$Relative) {
>   $name = Split-Path $Relative -Leaf
>   if ($Relative.StartsWith('benchcad/') -and $BenchcadHeld -contains $name) {
>     return Join-Path $Into 'benchcad/edit-bench/held-invalid' "$name.held"
>   }
>   return Join-Path $Into $Relative
> }
> function Test-Hash([string]$Path, [string]$Sha256) {
>   return (Test-Path -LiteralPath $Path -PathType Leaf) -and
>     ((Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash -eq $Sha256)
> }
> function Get-Sha256([byte[]]$Bytes) {
>   return [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($Bytes)).ToLowerInvariant()
> }
> # Fetches one address into a file, and keeps the file only if its hash is the wanted one.
> function Save-Checked([string]$Address, [string]$Path, [string]$Sha256) {
>   New-Item -ItemType Directory -Force (Split-Path $Path) | Out-Null
>   $part = "$Path.part"
>   try {
>     Invoke-WebRequest -Uri $Address -OutFile $part -UserAgent $Agent -MaximumRetryCount 2 -RetryIntervalSec 3 -TimeoutSec 300
>   } catch {
>     Write-Host "  not fetched: $Address ($($_.Exception.Message))"
>     Remove-Item -LiteralPath $part -ErrorAction SilentlyContinue
>     return $false
>   }
>   if (-not (Test-Hash $part $Sha256)) {
>     Write-Host "  another file than the one that was measured: $Address"
>     Remove-Item -LiteralPath $part
>     return $false
>   }
>   Move-Item -Force -LiteralPath $part -Destination $Path
>   return $true
> }
> function Get-Address([string]$Base, [string]$Path) {
>   return $Base + '/' + (($Path -split '/' | ForEach-Object { [uri]::EscapeDataString($_) }) -join '/')
> }
>
> $failed = 0
> foreach ($set in $Sets) {
>   $prefix = $Folder[$set] + '/'
>   $files = @($Wanted.Keys | Where-Object { $_.StartsWith($prefix) })
>   $missing = @($files | Where-Object { -not (Test-Hash (Get-LocalPath $_) $Wanted[$_]) })
>   $fetched = 0
>   if ($missing.Count -gt 0 -and -not $CheckOnly) {
>     Write-Host "${set}: fetching $($missing.Count) of $($files.Count) files"
>     switch ($set) {
>       'nist' {
>         $archive = Join-Path $Into 'nist/NIST-PMI-STEP-Files.zip'
>         if ((Test-Hash $archive $NistArchiveSha256) -or (Save-Checked $NistArchive $archive $NistArchiveSha256)) {
>           Expand-Archive -LiteralPath $archive -DestinationPath (Join-Path $Into 'nist/files') -Force
>         }
>       }
>       'stepcode' {
>         foreach ($file in $missing) {
>           $null = Save-Checked (Get-Address $StepcodeFiles $file.Substring($prefix.Length)) (Get-LocalPath $file) $Wanted[$file]
>         }
>       }
>       'solidcraft' {
>         foreach ($file in $missing) {
>           $null = Save-Checked (Get-Address $SolidcraftTests $file.Substring($prefix.Length)) (Get-LocalPath $file) $Wanted[$file]
>         }
>       }
>       'benchcad' {
>         # Each row holds one pair: the part before and after an edit, as base64 text.
>         $total = 1
>         for ($offset = 0; $offset -lt $total; $offset += 100) {
>           $page = Invoke-RestMethod -Uri "$BenchcadRows&offset=$offset&length=100" -UserAgent $Agent -MaximumRetryCount 3 -RetryIntervalSec 5 -TimeoutSec 600
>           $total = $page.num_rows_total
>           foreach ($entry in $page.rows) {
>             foreach ($which in 'orig', 'gt') {
>               $file = "benchcad/edit-bench/steps/$($entry.row.record_id)_$which.step"
>               if (-not $Wanted.Contains($file)) { continue }
>               $path = Get-LocalPath $file
>               if (Test-Hash $path $Wanted[$file]) { continue }
>               $bytes = [Convert]::FromBase64String($entry.row."${which}_step")
>               if ((Get-Sha256 $bytes) -ne $Wanted[$file]) {
>                 Write-Host "  another file than the one that was measured: $file"
>                 continue
>               }
>               New-Item -ItemType Directory -Force (Split-Path $path) | Out-Null
>               [IO.File]::WriteAllBytes($path, $bytes)
>             }
>           }
>           Write-Host "  rows $offset to $([Math]::Min($offset + 100, $total)) of $total"
>         }
>       }
>     }
>     $still = @($missing | Where-Object { -not (Test-Hash (Get-LocalPath $_) $Wanted[$_]) })
>     $fetched = $missing.Count - $still.Count
>     $missing = $still
>   }
>   $absent = @($missing | Where-Object { -not (Test-Path -LiteralPath (Get-LocalPath $_)) }).Count
>   Write-Host ("{0}: {1} of {2} files match their SHA-256 ({3} fetched now, {4} not there, {5} with another hash)" -f
>     $set, ($files.Count - $missing.Count), $files.Count, $fetched, $absent, ($missing.Count - $absent))
>   $failed += $missing.Count
> }
> if ($failed -gt 0) {
>   Write-Host "$failed file(s) are missing or are not the files that were measured"
>   exit 1
> }
> ```
<!-- context:end -->

## Connections
- [[Get-Address()]] - `contains` [EXTRACTED]
- [[Get-LocalPath()]] - `contains` [EXTRACTED]
- [[Get-Sha256()]] - `contains` [EXTRACTED]
- [[Save-Checked()]] - `contains` [EXTRACTED]
- [[Test-Hash()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370