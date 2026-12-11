---
source_file: "docs/reports/P6.md"
type: "document"
community: "Community 153"
location: "L67"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_153
---

# Item 5. Every public file with today's engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP6|docs/reports/P6.md]] › P6 report: hardening on real files
> **Item 5. Every public file with today's engine**
>
> 1,595 files, none failed to load. Three hold no solid: `nist_ftc_08_asme1_ap242-e1-tg` (triangles
> only), `thread_crest_band` and `tiny_rounds_coarse_tolerance` (content that is not supported).
>
> | | Now | Before |
> |---|---|---|
> | Side against the ray count | 3,442,897 points, 0 disagree | 3,429,061, 0 disagree |
> | Distance outside its bound, against brute force (1,493 files) | reference 2,664,000 points, bricks 2,225,415: 0 | 100 files: 0 |
>
> | Folder | Files | Points compared | Certified | Widest bound |
> |---|---|---|---|---|
> | BenchCAD | 1,493 | 3,229,574 | 99.9% | 0.0312 mm |
> | SolidCraft | 58 | 118,220 | 100% | 23.2 mm (10.3 mm where the side is known) |
> | NIST | 33 | 63,980 | 100% | 0.101 mm |
> | STEPcode | 4 | 17,123 | 99.8% | |
> | Demo and others | 7 | 14,000 | 100% | |
>
> Three of the points differ from the brute force by up to 0.03 mm, and there the brute force is
> wrong: its points lie just inside a round hole, beyond the edge of the face. Faces not evaluated: 6
> in BenchCAD (an edge on a hyperbola, too far out) and 2 in SolidCraft (a curve that is not read).
>
> Of the entity kinds that appear, 72 are read, 185 are ignored and 23 are not supported:
> triangulated shapes, wireframe and surface models, open shells (14 files), composite curves (8),
> polylines (7), geometric curve sets (22) and others. The most frequent diagnostics: `brep.gap` 67
> files, `brep.shared_edge` 39, `step.unsupported_content` 35, `brep.loop_turned` 23,
> `step.no_product_structure` 20, `face_set.crossing` 10.
>

Open in VS Code: [docs/reports/P6.md:67](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P6.md:67)
<!-- context:end -->

## Connections
- [[dot-gap()]] - `references` [INFERRED]
- [[P6 report hardening on real files]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_153