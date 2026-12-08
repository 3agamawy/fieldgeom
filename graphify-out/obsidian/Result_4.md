---
source_file: "docs/reports/DESIGNS.md"
type: "document"
community: "Community 289"
location: "L6"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_289
---

# Result

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[DESIGNS|docs/reports/DESIGNS.md]] › Parts designed here: exact distances, on the GPU
> **Result**
>
> | Mark | Result |
> |---|---|
> | No wrong answers against the STEP version of the same part | 0 wrong, on the processor and on the GPU |
> | Within 0.001 mm at 99% of the points or more, the rest marked as not exact | 20,000 of 20,000 points on the processor, 50,000 of 50,000 on the GPU |
>
> The part is `milled_part`: a plate with a boss, a chamfer, a fillet, a bore, counterbored holes, a
> pocket and a side hole (41 faces). Its STEP version was written by Open CASCADE, which is used for
> tests only. On the processor the largest difference is 6.4e-13 mm. Of 6,000 test points the formula
> alone was exact at 4,412, and the table is exact at all of them.
>
> | Design | Faces | Table made in | Exact before, of 6,000 | Exact now |
> |---|---|---|---|---|
> | `milled_part` | 41 | 278 ms | 4,412 | 6,000 |
> | `rounded_pocket` (rounded corners and floor) | 23 | 232 ms | 5,622 | 6,000 |
> | `demo_block` | 13 | 21 ms | 5,863 | 6,000 |
> | `block_with_hole` | 7 | 7 ms | 5,938 | 6,000 |
>
> The GPU prepares the bricks of `milled_part` in 0.16 s and those of `rounded_pocket` in 0.04 s.
>
> **Random designs.** Of 3,000, 207 turned out empty, 2,780 got a table and 13 were refused. 0 wrong
> at 620,700 points. This run was made before the case of the rounded pocket was added. A run of 150
> is part of the normal tests.
>

Open in VS Code: [docs/reports/DESIGNS.md:6](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/DESIGNS.md:6)
<!-- context:end -->

## Connections
- [[Parts designed here exact distances, on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_289