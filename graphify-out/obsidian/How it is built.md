---
source_file: "docs/specs/P4.md"
type: "document"
community: "Community 307"
location: "L27"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_307
---

# How it is built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP4|docs/specs/P4.md]] › P4: the web viewer
> **How it is built**
>
> - `fg_service` is a small program around the engine. It listens on this computer only and wants a key
>   that it makes at each start. It connects to nothing. Files stay in memory: nothing is
>   written to disk, and a file is forgotten when it is closed or the program ends.
> - Started with `--listen ADDRESS` it also answers the others on the local network at that one
>   address, still only with the key (`docs/RUNBOOK.md`, decision G51). It never listens on every
>   address at once.
> - The page draws. It does not compute geometry: a click is a ray that the engine follows in the
>   field, never in the triangles.
> - Cuts for looking may come from the GPU, within 0.001 mm, and show their own bound. A probe is always
>   the reference, with every bit.
>

Open in VS Code: [docs/specs/P4.md:27](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P4.md:27)
<!-- context:end -->

## Connections
- [[P4 the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_307