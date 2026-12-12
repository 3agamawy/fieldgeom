---
source_file: "docs/specs/C3.md"
type: "document"
community: "Community 84"
location: "L69"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What the owner answered, and what is still asked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C3|docs/specs/C3.md]] › C3 specification: cut playback, 3-axis and 3+2
> **What the owner answered, and what is still asked**
>
> Answered on 2026-12-11 (`DECISIONS.md`, U59):
>
> - **B10: what the toolpath format keeps.** Arcs as arcs, the tool axis as a direction, smooth
>   curves as curves, and which surface of the field each stretch belongs to. G-code is the first
>   thing read and written. A style of our own, straight to the motors, is to follow when there are
>   a controller and motion drivers of our own (`OPEN_QUESTIONS.md`, C6). So nothing in the format
>   may assume G-code: G-code is one reader and one writer beside it.
> - **The first G-code.** The first machine is a Mazak Variaxis 630-5X of 2006 with a Mazatrol
>   640M control. The reader takes the EIA/ISO programs of that control first. The brief names G0
>   to G3 in absolute coordinates as the least.
> - **Gouges.** No number is fixed in the engine. Every overcut is reported with its depth and its
>   bound, and the limit that makes it a fault is an input of each job, for the program or for a
>   surface.
>
> Still asked before C3 starts:
>
> - **Whether work offsets and a tool table are read in this step.**
> - **The travel of the machine and the ranges of its rotary axes.** The documents read for it
>   hold no figure. They are to be read from the stroke limits stored in the control, or taken from
>   the maker's public data sheet, and shown to the owner.
> - **Where the tools of a program come from** until #13: proposal, a nominal tool for each tool
>   number, given beside the program.

Open in VS Code: [docs/specs/C3.md:69](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C3.md:69)
<!-- context:end -->

## Connections
- [[C3 specification cut playback, 3-axis and 3+2]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84