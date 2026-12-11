---
source_file: "docs/reports/P6.md"
type: "document"
community: "Community 275"
location: "L120"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_275
---

# Item 7. Loose ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP6|docs/reports/P6.md]] › P6 report: hardening on real files
> **Item 7. Loose ends**
>
> 1. **F6: yes, for whole answers.** Parts without a freeform face had become 14 to 32% slower on the
>    GPU, because the code for freeform faces sat in the same kernel. Compiled once with and once
>    without it, whole answers are 4.5% slower at most. The kernel alone is 6 to 7% slower on 2 of 4
>    parts (`specs/FREEFORM_GPU.md`).
> 2. **The test assembly's 7.9% of points outside its bricks: explained.** They are not outside. They
>    are where parts touch, and there the GPU does not decide which face is the boundary. Of 866,714
>    points 68,155 are left: 67,733 now say "not settled together" and 422 "no side".
> 3. **The bar:** without the GPU it stood still at most 1.8 s on three public parts.
> 4. `reports/P4.md` is written.
>
> **A check that looked wrong.** On ctc02 `fg_speed_check` printed "largest difference 1.11e-02 mm"
> beside "wrong 0". The answer was right and the check was not: the GPU said 0.041254 mm, and the
> place the reference names is 0.041254 mm away. For a point within the file's gaps the check took off
> the gaps of the whole file, where the reference had added only those nearby, and then allowed an
> error as large as the distance. Put right, 40,000 points on ctc02 show 0 wrong and at most
> 0.000043 mm. The test of the bricks had the same fault and passes without it.

Open in VS Code: [docs/reports/P6.md:120](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P6.md:120)
<!-- context:end -->

## Connections
- [[P6 report hardening on real files]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_275