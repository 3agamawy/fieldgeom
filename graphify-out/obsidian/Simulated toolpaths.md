---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 333"
location: "L11"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_333
---

# Simulated toolpaths

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FORMULA_12|docs/reports/FORMULA.md]] › The formula of a design on the GPU
> **Simulated toolpaths**
>
> 1,000 toolpaths of 1,024 tool places each, a 6 mm ball-nosed tool in a holder (32 balls). At each
> place the tool comes down until its tip touches the part, which is the hardest case. "Bricks" is
> the way used until now, on the same GPU.
>
> | Design | Tool | Ready, formula | Ready, table and bricks | Toolpaths/s, formula | Toolpaths/s, bricks | Unsure places, of 1,024,000 |
> |---|---|---|---|---|---|---|
> | `block_with_hole` | from above | 0.6 ms | 23 ms | 20,368 | 14,824 | 0 |
> | | from all sides | | | 28,891 | 16,369 | 0 |
> | `rounded_pocket` | from above | 0.7 ms | 228 ms | 19,098 | 12,278 | 0 |
> | | from all sides | | | 22,023 | 13,151 | 1 |
> | `milled_part` | from above | 0.8 ms | 305 ms | 2,762 | 8,608 | 1 |
> | | from all sides | | | 4,210 | 7,742 | 812 |
>
> - **Unsure** means: the formula cannot tell whether the tool cuts in there. It says so, and gives the
>   least clearance that is certain.
> - At 15 places the tool is right at the limit of 0.01 mm, and the two ways count it differently. The
>   clearances agree within their stated errors there.
> - **Versions of a design:** 1,000 values of one size, each with one toolpath. 24,985 versions a second
>   for `block_with_hole` and 1,736 for `milled_part`, changing and compiling on one thread included.
>   With the table it is about 3 a second for `milled_part`, from its 305 ms.
> - **A fixture stays on the GPU** while the designs beside it are swapped. Tested, not timed yet.
>

Open in VS Code: [docs/reports/FORMULA.md:11](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md:11)
<!-- context:end -->

## Connections
- [[The formula of a design on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_333