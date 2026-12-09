---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 306"
location: "L63"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_306
---

# Build it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RUNBOOK|docs/RUNBOOK.md]] › Runbook: the web viewer
> **Build it**
>
> Needs the toolchain of `ENVIRONMENT.md` and Node.js (here: `D:\node-v26.14.0`).
>
> ```powershell
> pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1     # the engine, the service, the tests
>
> $env:Path = "D:\node-v26.14.0;" + $env:Path                     # the page
> cd apps/web
> npm ci --ignore-scripts
> npm test
> npm run build
> ```
>
> Everything the page offers, done and checked in a real browser without a window:
>
> ```powershell
> node apps/web/test/browser.mjs build/default/apps/fg_service.exe "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe" out/web
> ```
>

Open in VS Code: [docs/RUNBOOK.md:63](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:63)
<!-- context:end -->

## Connections
- [[Runbook the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_306