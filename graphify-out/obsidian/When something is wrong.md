---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 422"
location: "L107"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_422
---

# When something is wrong

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RUNBOOK|docs/RUNBOOK.md]] › Runbook: the web viewer
> **When something is wrong**
>
> | What you see | What to do |
> |---|---|
> | "The viewer is not built yet" | Build it, above |
> | "Only … GB of memory is free: not started" | Close something large and start again |
> | "The viewer's program does not answer" | The black window was closed: start it again |
> | "open the viewer with its start link" | Use the link from the black window |
> | "cannot listen at … the address is not one of this computer's" | Check the address with `ipconfig`: it changes when the network gives out a new one |
> | The others cannot reach the link | Check the firewall rule above (address, port, Private network) |
> | A load or a job fails with "bad allocation" | The part needs more memory than the limit allows. Close other programs and start again, or set `FG_GENTLE_GB` |

Open in VS Code: [docs/RUNBOOK.md:107](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:107)
<!-- context:end -->

## Connections
- [[Runbook the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_422