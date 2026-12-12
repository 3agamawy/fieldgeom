---
source_file: "docs/reports/STEP3.md"
type: "document"
community: "Community 280"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# Step 3: the view, finished

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP3|docs/reports/STEP3.md]]
> **Step 3: the view, finished**
>
> 2026-12-06. Criteria: `specs/P2.md`, section 13. Both compilers pass 373 of 373 tests.
>
> | # | Criterion | Result |
> |---|---|---|
> | 36 | Legend | pass: each of the four slice layers has a title with its unit and a scale or a list of its colours. The read-out names the layer shown |
> | 37 | Layout | pass: no two panels overlap at 1280 x 720 and 1920 x 1080, on the RC chassis and on the largest file, in each of the four layers with a face or an edge selected and a sample read out. The page measures its own panels, and pictures were taken |
> | 38 | Speed on the largest file | measured (below). The targets are yours to set |
> | 39 | Shaded view for shape files | pass on the demo block, the RC chassis and the small test block |
>
> The overlap check ran in windows of 1280 x 720 and 1920 x 1080 whose page area was 1250 x 625 and
> 1890 x 985, so in a little less room than the criterion asks. The pictures are full size.
>
> **Criterion 38: the numbers**
>
> The largest public file is a sprocket of the BenchCAD set: 9.8 MB, 2,930 faces, 6,837 edges.
> Measured in Microsoft Edge at 1920 x 1080 on this computer (GeForce GTX 1080).
>
> | | Largest file | RC chassis (60,230 triangles) | Proposed target |
> |---|---|---|---|
> | Page size | 2.7 MB | 3.4 MB | 5 MB at most |
> | Opening the page (3 runs) | 0.55 to 0.71 s | 0.65 to 0.71 s | 1.5 s at most |
> | One frame while turning (6 runs) | 0.3 to 2.4 ms | 0.4 to 0.5 ms | 16 ms at most, 60 frames a second |
> | Writing the page with `fg view` | 15.2 s | 14.1 s | 30 s at most |
>
> Almost all of the writing time is the CPU reference evaluator. Without slices the largest file
> takes 0.27 s. Making that fast is what step 4, the GPU check, is about.
>
> **Criterion 39: the numbers**
>
> | Shape | Triangles | Tolerance | Farthest of the points probed while drawing | Farthest of 100,000 seeded points | Farthest true point from the drawing (5,000) |
> |---|---|---|---|---|---|
> | Small test block | 5,568 | 0.0129 mm | 0.0121 mm (16,704 points) | 0.0121 mm | 0.0121 mm |
> | Demo block | 10,888 | 0.0187 mm | 0.0182 mm (32,662) | 0.0182 mm | 0.0181 mm |
> | RC chassis | 60,230 | 0.0686 mm | 0.0677 mm (180,660) | 0.0661 mm | 0.0440 mm |
>
> The tolerance is a four-thousandth of the diagonal of the shape's box, as for curved edges. Every
> distance is an upper bound, from the engine's certified answers. On an edge, and where two faces
> coincide, nothing is certified: there it comes from one point that is certainly inside and one
> that is certainly outside, close together, with the surface between them. Each surface is closed,
> and no triangle is outside the tolerance.
>
> Not proven: points of the drawn surface between the probed ones. A wall or a gap thinner than the
> smallest cell (0.134 mm on the chassis) can be missing. The page says both.
>
> **STEP files.** `fg view --surface` draws them too, outside the criterion and not tested on the
> public folders. Three were tried: 11 to 42 s each. Where a face is not evaluated yet (B-spline
> surfaces, P5) the drawing has a hole, and the page says so.
>
> How it is built: `DECISIONS.md`, V1 to V6.

Open in VS Code: [docs/reports/STEP3.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP3.md:1)
<!-- context:end -->

## Connections
- [[Criterion 38 the numbers]] - `contains` [EXTRACTED]
- [[Criterion 39 the numbers]] - `contains` [EXTRACTED]
- [[STEP3]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280