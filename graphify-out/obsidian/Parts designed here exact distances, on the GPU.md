---
source_file: "docs/reports/DESIGNS.md"
type: "document"
community: "Community 58"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_58
---

# Parts designed here: exact distances, on the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[DESIGNS_1|docs/reports/DESIGNS.md]]
> **Parts designed here: exact distances, on the GPU**
>
> 2026-12-07. First of the three items agreed after step 5 (`TASKS.md`), through a table of faces,
> edges and corners that the engine works out from a design's formula (`DECISIONS.md`, U33 and G32).
>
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
> **How a design is answered**
>
> - On the processor the formula answers where it is certain of its distance, and the table answers
>   the rest. So a plain 5 mm stays 5 mm, without rounding in the last digit.
> - On the GPU the table is cut into bricks like a STEP solid.
> - Every answer names the piece of the design whose face is nearest, as before.
> - Where no table can be made, the engine says why (`scene.no_faces`) and gives the marked bounds it
>   gave before.
>
> **What it does not do**
>
> - **The check is by samples, not a proof.** A finished table must be closed, and it is held against
>   the formula on both sides of its faces. A mistake smaller than the samples could pass.
> - **Surfaces that touch are the hard part.** Where the numbers cannot tell, the design is refused,
>   or since 2026-12-08 only the places near a face that cannot be evaluated (`SIMULATE.md`).
> - **No table for a design with an offset** (`rc_chassis`, `one_of_everything`).
> - **No table for a design that holds a STEP solid**, such as soft jaws cut from a part
>   (`OPEN_QUESTIONS.md`, B14).
> - **Edges that are no line, circle or ellipse are fitted** to within 0.000001 mm, and the processor
>   is slow near them.
> - **The table is made again after every change**, but quicker since 2026-12-08: 91 ms in place of 262
>   for `milled_part` (`SIMULATE.md`).

Open in VS Code: [docs/reports/DESIGNS.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/DESIGNS.md:1)
<!-- context:end -->

## Connections
- [[DESIGNS_1]] - `contains` [EXTRACTED]
- [[How a design is answered]] - `contains` [EXTRACTED]
- [[Result_6]] - `contains` [EXTRACTED]
- [[What it does not do_3]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_58