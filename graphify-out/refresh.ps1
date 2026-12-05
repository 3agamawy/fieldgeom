# Refresh the fieldgeom knowledge graph and its Obsidian vault after changes.
#
#   pwsh -NoProfile -File graphify-out\refresh.ps1
#
# Free: code is re-read through the AST, with no LLM. Changed docs are only flagged (the last
# step says so); re-reading them needs Claude (the /graphify --update flow, using the notes in
# graphify-out\tools\semantic), and then this script runs again.
# The update re-clusters: communities whose members changed get named after their busiest node
# until they are labelled again.
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)            # the fieldgeom folder
$env:PATH = "$HOME\.local\bin;" + $env:PATH               # where uv puts graphify; a VS Code shell may lack it
$env:PYTHONHASHSEED = '0'                                  # the same graph clusters the same way
$py = if (Test-Path graphify-out\.graphify_python) { Get-Content graphify-out\.graphify_python } else { 'python' }

graphify update .
if ($LASTEXITCODE) { throw "graphify update failed with exit code $LASTEXITCODE" }
graphify export obsidian
if ($LASTEXITCODE) { throw "graphify export obsidian failed with exit code $LASTEXITCODE" }
& $py -I graphify-out\enrich_vault.py
if ($LASTEXITCODE) { throw "enrich_vault.py failed with exit code $LASTEXITCODE" }
graphify check-update .
