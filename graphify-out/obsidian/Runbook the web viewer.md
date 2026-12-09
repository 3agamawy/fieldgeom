---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 306"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_306
---

# Runbook: the web viewer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RUNBOOK|docs/RUNBOOK.md]]
> **Runbook: the web viewer**
>
> **Start it**
>
> Double-click `start_viewer.bat` in the project folder. A black window opens and the browser shows the
> page. Closing the black window ends the viewer and forgets every file.
>
> The link in the black window holds a key that is made new at each start. The page works on this
> computer only. Nothing is sent anywhere and nothing is written to disk.
>
> **What to try**
>
> 1. Drop a STEP file on the page, or press **Open a file**. The outline comes first, then the solid.
> 2. Left side: **Not read** lists what the file holds that was not converted, with the reason.
> 3. Click the part. The engine follows the click in the field and says the place, the face and the
>    error bound. A second click adds the distance from the first one: compare it with the drawing.
> 4. Type a place such as `20 15 3` and press **Probe**: the distance from there to the surface.
>    Negative is inside the material.
> 5. **Cut** x, y or z, and move the slider. The cut shows the distance, the error bound, the nearest
>    face or the status.
> 6. Drop an STL of the same part on the page. Blue is too little material, orange is too much. Its
>    numbers are read as millimetres. The map looks from the STL to the part, so a piece that is
>    missing from the STL altogether shows only as a gap.
> 7. Click a part or a face in the tree on the left to light it up.
>
> Dragging turns the part, the wheel zooms, the right mouse button moves it.
>
> Parts with freeform (B-spline) faces work, and their solid and cuts are slow: the processor computes
> them. Everything that runs long has a Cancel button. Clicks work without the solid.
>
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
> **When something is wrong**
>
> | What you see | What to do |
> |---|---|
> | "The viewer is not built yet" | Build it, above |
> | "Only … GB of memory is free: not started" | Close something large and start again |
> | "The viewer's program does not answer" | The black window was closed: start it again |
> | "open the viewer with its start link" | Use the link from the black window |
> | A load or a job fails with "bad allocation" | The part needs more memory than the limit allows. Close other programs and start again, or set `FG_GENTLE_GB` |

Open in VS Code: [docs/RUNBOOK.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:1)
<!-- context:end -->

## Connections
- [[Build it]] - `contains` [EXTRACTED]
- [[RUNBOOK]] - `contains` [EXTRACTED]
- [[Start it]] - `contains` [EXTRACTED]
- [[What to try]] - `contains` [EXTRACTED]
- [[When something is wrong]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_306