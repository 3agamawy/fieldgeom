---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 335"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_335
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
> **Two more options**
>
> Both go after `start_viewer.bat`, as `--listen` does.
>
> - `--gpu-memory MB`: what the GPU tables of all open files may take together. Without it the viewer
>   learns it at the start from the GPU's free memory and the memory it may take. One file
>   takes at most what is left less a quarter of the whole, so a smaller file opened after a large one
>   still finds room; what does not fit goes to the GPU in parts of space, or to the processor. The
>   page shows "memory: used of allowed", and for a file left to the processor for memory, how much
>   it would need. Closing a file gives its memory back.
> - `--overlap-check all|freeform`: which solids are searched, as they are read, for a surface that
>   passes through itself (a warning under **Not read**). `all`, the default,
>   searches every solid; `freeform` only those with a freeform face, as before 2026-12-09. Loading
>   the 1,595 public sample files takes 107.9 s with `all` and 91.9 s with `freeform` (P6, item 4).
>
> **What to try**
>
> 1. Drop a STEP file on the page, or press **Open a file**. The outline comes first, then the solid.
>
> *… 57 more lines in the source.*

Open in VS Code: [docs/RUNBOOK.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:1)
<!-- context:end -->

## Connections
- [[Build it]] - `contains` [EXTRACTED]
- [[RUNBOOK]] - `contains` [EXTRACTED]
- [[Share it on the local network]] - `contains` [EXTRACTED]
- [[Start it]] - `contains` [EXTRACTED]
- [[Two more options]] - `contains` [EXTRACTED]
- [[What to try]] - `contains` [EXTRACTED]
- [[When something is wrong]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_335