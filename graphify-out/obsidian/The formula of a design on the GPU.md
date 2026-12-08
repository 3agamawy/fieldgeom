---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 269"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_269
---

# The formula of a design on the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FORMULA_9|docs/reports/FORMULA.md]]
> **The formula of a design on the GPU**
>
> 2026-12-07, GTX 1080 and i7-8700K (8 threads). First part of "small changes, with a fixture"
> (`TASKS.md`). The GPU runs the formula of a design itself. No table of faces and no bricks are made.
>
> | Agreed mark | Result |
> |---|---|
> | Ready in under 47 ms, the time of the STEP version | 0.6 to 0.8 ms, the file read and compiled |
> | No wrong answers | 0, against the table, at every point and tool place below |
>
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
> **Single distances**
>
> 100,000 points for each of 17 designs, half of them close to the surface: 0 wrong. 90% to 100% of
> them are exact, with a stated error of 0.0015 mm at most and of less than 0.001 mm on all designs but
> `milled_part`. The others know their side and one end of the distance, or are too close to the
> surface to tell. The table still answers those.
>
> **How it works**
>
> - The design becomes a list of simple shapes. The GPU works out all of them at each point, in
>   float32 with a bound on every rounding. Processor and GPU give the same bits.
> - **Shapes drawn in pieces become one.** A pocket is often drawn as boxes, cylinders and rings that
>   overlap, and the faces between them are not there. The formula recognises plates with rounded
>   corners, slots, and round or ball-nosed floors. `rounded_pocket` goes from 21 shapes to 2. Without
>   this, 8% of the tool places on that part were unsure.
> - **A cut that ends outside the part has no end.** That end would only be in the way.
> - **Rims and chamfer edges** get one more look, from the place where the missing face would be.
>
> **What it does not do**
>
> - **It slows down with the number of shapes.** At 18 shapes the bricks are 2 to 3 times as fast, once
>   they are made. For many toolpaths on one complex design that does not change, bricks stay better.
> - **Other pockets drawn in pieces**, such as an L, keep their seams, and tool places near those can be
>   unsure.
> - **The stated error grows with the size of the part.** `milled_part` is 100 mm long and has
>   the 0.0015 mm above. Larger parts are not measured.
>
> *… 21 more lines in the source.*

Open in VS Code: [docs/reports/FORMULA.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md:1)
<!-- context:end -->

## Connections
- [[FORMULA_9]] - `contains` [EXTRACTED]
- [[How it works]] - `contains` [EXTRACTED]
- [[Simulated toolpaths]] - `contains` [EXTRACTED]
- [[Single distances]] - `contains` [EXTRACTED]
- [[The same test on an RTX 5070]] - `contains` [EXTRACTED]
- [[What it does not do_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_269