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
> computer only, unless you share it (below). Nothing is sent anywhere and nothing is written to disk.
>
> **Share it on the local network**
>
> Others on the same network can open the viewer in their browser. Everyone with the link sees every
> file that is open, and the link travels unencrypted (plain http): share it only on a network you
> trust.
>
> 1. Find this computer's address on the network: run `ipconfig` and read the `IPv4 Address` of the
>    adapter in use, such as `192.168.1.20`.
> 2. Once, an administrator lets the others in through the firewall. In PowerShell, run as
>    administrator, with that address and a port of your choice:
>
>    ```powershell
>    New-NetFirewallRule -DisplayName "fieldgeom viewer" -Direction Inbound -Action Allow `
>      -Protocol TCP -LocalAddress 192.168.1.20 -LocalPort 8765 -RemoteAddress LocalSubnet -Profile Private
>    ```
>
>    The network must be set to Private in Windows. To take the rule away again:
>    `Remove-NetFirewallRule -DisplayName "fieldgeom viewer"`.
> 3. Start the viewer with that address and port:
>
>    ```powershell
>    .\start_viewer.bat --listen 192.168.1.20 --port 8765
>    ```
>
>    The black window prints the link to send, and says that everyone with the link sees every open
>    file. Send the whole link: the key is in it, and without the key the viewer refuses.
> 4. Closing the black window ends the viewer for everyone. The next start makes a new key, so the
>    old link stops working.
>
> Without `--listen` the viewer answers on this computer only (`127.0.0.1`). It never listens on every
> address at once: `--listen 0.0.0.0` is refused.
>
> **What to try**
>
> 1. Drop a STEP file on the page, or press **Open a file**. The outline comes first, then the solid.
>    The bar names the round and step of the drawing; a first picture of the solid shows on the way.
>    Above "Outline after …", the page says how much of the solid and of a cut the GPU answered and
>    how much the processor, or why the GPU was not used.
> 2. Left side: **Not read** lists what the file holds that was not converted, with the reason.
>    **Loosest seams** lists where the file's edges and faces miss each other most.
> 3. Click the part. The engine follows the click in the field and says the place, the face and the
>    error bound. **The face** gives the face's numbers as the file has them: radius and diameter,
>    axis, cone angle and end radii, the normal of a plane, its edges and the faces next to it. A
>    second click adds the distance from the first one: compare it with the drawing.
> 4. Type a place such as `20 15 3` and press **Probe**: the distance from there to the surface.
>    Negative is inside the material.
> 5. **Cut** x, y or z, and move the slider. The cut shows the distance, the error bound, the nearest
>    face or the status.
> 6. Drop an STL of the same part on the page. Blue is too little material, orange is too much. Its
>    numbers are read as millimetres. The map looks from the STL to the part, so a piece that is
>
> *… 41 more lines in the source.*

Open in VS Code: [docs/RUNBOOK.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:1)
<!-- context:end -->

## Connections
- [[Build it]] - `contains` [EXTRACTED]
- [[RUNBOOK]] - `contains` [EXTRACTED]
- [[Share it on the local network]] - `contains` [EXTRACTED]
- [[Start it]] - `contains` [EXTRACTED]
- [[What to try]] - `contains` [EXTRACTED]
- [[When something is wrong]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_306