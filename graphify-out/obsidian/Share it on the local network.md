---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 335"
location: "L11"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_335
---

# Share it on the local network

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RUNBOOK|docs/RUNBOOK.md]] › Runbook: the web viewer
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

Open in VS Code: [docs/RUNBOOK.md:11](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:11)
<!-- context:end -->

## Connections
- [[Runbook the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_335