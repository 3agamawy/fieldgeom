---
source_file: "docs/reports/VIEWER_FIXES.md"
type: "document"
community: "Community 348"
location: "L46"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_348
---

# Why `tests/data/determinism/field.txt` changed (items 1 and 5)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsVIEWER_FIXES|docs/reports/VIEWER_FIXES.md]] › The eleven fixes from the test of the web viewer
> **Why `tests/data/determinism/field.txt` changed (items 1 and 5)**
>
> The plan asks for answers to stay bit for bit the same. The determinism file is not a list of
> answers: it is a digest of the face set's identity, of samples at 1,500 points drawn from the solid's
> box plus 20%, and of closest points. So it changes when the box or the identity changes, even where
> every answer at a fixed point is the same.
>
> - Item 1 made the faces' boxes tight. The solid's box shrank, so the 1,500 points moved, and the
>   face set's identity holds the boxes. Answers at fixed points, old code against new, 2,000 points
>   on each of the six frustum test solids: identical on the three upright ones; on the two tilted
>   ones and the one up to its apex, the middles, the gradient, the face and the side identical, the
>   ends of the stated bound moved by at most 3.98e-13 mm (the rounding allowance follows the reach,
>   which comes from the boxes). The change to where an apex is decided came after this comparison,
>   and the comparison was not repeated: "bit for bit" is only partly checked for item 1.
> - Item 5 made the bound local on purpose (decision G50): the identity now holds each face's gap,
>   and the bounds near tight faces are narrower. What the plan asks to stay the same there is the
>   bricks (mark E5); the brick and GPU tests, which compare bits, passed at the checkpoints.
>

Open in VS Code: [docs/reports/VIEWER_FIXES.md:46](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/VIEWER_FIXES.md:46)
<!-- context:end -->

## Connections
- [[The eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_348