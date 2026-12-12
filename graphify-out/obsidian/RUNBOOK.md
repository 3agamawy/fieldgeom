---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 422"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_422
---

# RUNBOOK.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/RUNBOOK.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md) · 117 lines

Recent commits:

- 2026-12-10 · `96a9aa885` · docs: the reports of P6 and of the viewer's marks (P4)
- 2026-12-10 · `408a338ec` · docs: the overlap check's load times, measured again on a quiet computer
- 2026-12-10 · `49b538ba9` · docs: decisions G52 to G55, and the options of P6 items 1 and 4
- 2026-12-09 · `f8ccd8241` · Docs: the viewer fixes' report, task list, runbook and P4 spec
- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

### Full text

#### Runbook: the web viewer

##### Start it

Double-click `start_viewer.bat` in the project folder. A black window opens and the browser shows the
page. Closing the black window ends the viewer and forgets every file.

The link in the black window holds a key that is made new at each start. The page works on this
computer only, unless you share it (below). Nothing is sent anywhere and nothing is written to disk.

##### Share it on the local network

Others on the same network can open the viewer in their browser. Everyone with the link sees every
file that is open, and the link travels unencrypted (plain http): share it only on a network you
trust.

1. Find this computer's address on the network: run `ipconfig` and read the `IPv4 Address` of the
   adapter in use, such as `192.168.1.20`.
2. Once, an administrator lets the others in through the firewall. In PowerShell, run as
   administrator, with that address and a port of your choice:

   ```powershell
   New-NetFirewallRule -DisplayName "fieldgeom viewer" -Direction Inbound -Action Allow `
     -Protocol TCP -LocalAddress 192.168.1.20 -LocalPort 8765 -RemoteAddress LocalSubnet -Profile Private
   ```

   The network must be set to Private in Windows. To take the rule away again:
   `Remove-NetFirewallRule -DisplayName "fieldgeom viewer"`.
3. Start the viewer with that address and port:

   ```powershell
   .\start_viewer.bat --listen 192.168.1.20 --port 8765
   ```

   The black window prints the link to send, and says that everyone with the link sees every open
   file. Send the whole link: the key is in it, and without the key the viewer refuses.
4. Closing the black window ends the viewer for everyone. The next start makes a new key, so the
   old link stops working.

Without `--listen` the viewer answers on this computer only (`127.0.0.1`). It never listens on every
address at once: `--listen 0.0.0.0` is refused.

##### Two more options

Both go after `start_viewer.bat`, as `--listen` does.

- `--gpu-memory MB`: what the GPU tables of all open files may take together. Without it the viewer
  learns it at the start from the GPU's free memory and the memory it may take. One file
  takes at most what is left less a quarter of the whole, so a smaller file opened after a large one
  still finds room; what does not fit goes to the GPU in parts of space, or to the processor. The
  page shows "memory: used of allowed", and for a file left to the processor for memory, how much
  it would need. Closing a file gives its memory back.
- `--overlap-check all|freeform`: which solids are searched, as they are read, for a surface that
  passes through itself (a warning under **Not read**). `all`, the default,
  searches every solid; `freeform` only those with a freeform face, as before 2026-12-09. Loading
  the 1,595 public sample files takes 107.9 s with `all` and 91.9 s with `freeform` (P6, item 4).

##### What to try

1. Drop a STEP file on the page, or press **Open a file**. The outline comes first, then the solid.
   The bar names the round and step of the drawing; a first picture of the solid shows on the way.
   Above "Outline after …", the page says how much of the solid and of a cut the GPU answered and
   how much the processor, or why the GPU was not used.
2. Left side: **Not read** lists what the file holds that was not converted, with the reason.
   **Loosest seams** lists where the file's edges and faces miss each other most.
3. Click the part. The engine follows the click in the field and says the place, the face and the
   error bound. **The face** gives the face's numbers as the file has them: radius and diameter,
   axis, cone angle and end radii, the normal of a plane, its edges and the faces next to it. A
   second click adds the distance from the first one: compare it with the drawing.
4. Type a place such as `20 15 3` and press **Probe**: the distance from there to the surface.
   Negative is inside the material.
5. **Cut** x, y or z, and move the slider. The cut shows the distance, the error bound, the nearest
   face or the status.
6. Drop an STL of the same part on the page. Blue is too little material, orange is too much. Its
   numbers are read as millimetres. The map looks from the STL to the part, so a piece that is
   missing from the STL altogether shows only as a gap.
7. Click a part or a face in the tree on the left to light it up.
8. Open a second file and switch between the tabs: each keeps its camera and cut. A reload of the
   page shows the finished solids again without drawing them.

Dragging turns the part, the wheel zooms, the right mouse button moves it.

Parts with freeform (B-spline) faces work too. Where the GPU cannot decide, as close to some of
their edges, the processor answers, and that is slow. Everything that runs long has a Cancel button.
Clicks work without the solid.

##### Build it

Needs the toolchain of `ENVIRONMENT.md` and Node.js (here: `D:\node-v26.14.0`).

```powershell
pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1     # the engine, the service, the tests

$env:Path = "D:\node-v26.14.0;" + $env:Path                     # the page
cd apps/web
npm ci --ignore-scripts
npm test
npm run build
```

Everything the page offers, done and checked in a real browser without a window:

```powershell
node apps/web/test/browser.mjs build/default/apps/fg_service.exe "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe" out/web
```

##### When something is wrong

| What you see | What to do |
|---|---|
| "The viewer is not built yet" | Build it, above |
| "Only … GB of memory is free: not started" | Close something large and start again |
| "The viewer's program does not answer" | The black window was closed: start it again |
| "open the viewer with its start link" | Use the link from the black window |
| "cannot listen at … the address is not one of this computer's" | Check the address with `ipconfig`: it changes when the network gives out a new one |
| The others cannot reach the link | Check the firewall rule above (address, port, Private network) |
| A load or a job fails with "bad allocation" | The part needs more memory than the limit allows. Close other programs and start again, or set `FG_GENTLE_GB` |
<!-- context:end -->

## Connections
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Runbook the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_422