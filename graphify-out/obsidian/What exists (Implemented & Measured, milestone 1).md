---
source_file: "docs/specs/C2.md"
type: "document"
community: "Community 84"
location: "L19"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What exists (Implemented & Measured, milestone 1)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C2|docs/specs/C2.md]] › C2 specification: guaranteed interval culling for tool sweeps
> **What exists (Implemented & Measured, milestone 1)**
>
> - Every move has a box. A move whose box is certainly farther than the best answer so far is not
>   asked. The lower end of every move's answer is never below what its box says, so leaving it out
>   cannot change the result. Shown bit for bit on a cube with 60 moves (mark 156,
>   [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]).
> - That check still looks at the box of every move, one after the other. It is right, and it does
>   not scale: at 500,000 moves it is 500,000 looks for each point.
> - The layer for limits of memory and time (#33) exists over any evaluator. It is not wired to the
>   GPU.
>

Open in VS Code: [docs/specs/C2.md:19](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C2.md:19)
<!-- context:end -->

## Connections
- [[C2 specification guaranteed interval culling for tool sweeps]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84