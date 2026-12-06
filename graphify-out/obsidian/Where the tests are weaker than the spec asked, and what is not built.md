---
source_file: "docs/reports/P2.md"
type: "document"
community: "Expected Edge Data"
location: "L98"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# Where the tests are weaker than the spec asked, and what is not built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
> **Where the tests are weaker than the spec asked, and what is not built**
>
> - **Sphere and torus faces:** the slow in-trim reference is the Boolean twin, not a winding number.
> - **The fold edge (criterion 14)** is tested on a wedge, not on a cylinder lying on a slab. The
>   wedge fixture is not checked by the generator against itself.
> - **Sign comparisons** leave out points within 1e-9 mm of the twin's surface, and the in-trim
>   comparison leaves out points within 0.02 mm of a boundary.
> - **Faces on swept surfaces** (revolution, extrusion) are not bounded: their solid has no answer,
>   and a diagnostic says so. **A B-spline surface's numbers are not validated** before P5.
> - **The closest point** is given only where the witness check certifies it, and `fg probe` gives
>   it for a single point only.
> - **Queries take the compiled program**, not the scene object the architecture sketched.
> - **An assembly of more than 200,000 placed solids is refused.**
> - **Slice error bounds** are stored as float32, rounded up.
> - **Not verified:** nothing here was compared with another CAD system (question A5 is still open).
>

Open in VS Code: [docs/reports/P2.md:98](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:98)
<!-- context:end -->

## Connections
- [[P2 report, part 2a an imported file as a field, `fg probe`, slices in `fg view`]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Expected_Edge_Data