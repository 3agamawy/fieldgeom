---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 306"
location: "L43"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_306
---

# Two more options

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RUNBOOK|docs/RUNBOOK.md]] › Runbook: the web viewer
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

Open in VS Code: [docs/RUNBOOK.md:43](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:43)
<!-- context:end -->

## Connections
- [[Runbook the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_306