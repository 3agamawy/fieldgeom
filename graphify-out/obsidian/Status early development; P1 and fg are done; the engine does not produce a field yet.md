---
source_file: "README.md"
type: "concept"
community: "Community 168"
location: "L13"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Status: early development; P1 and fg are done; the engine does not produce a field yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Status:** early development. The engine reads STEP files and its own shape files, turns each part
> into a distance field with a certified error bound, and answers on the processor or on an NVIDIA GPU:
> `fg probe` at any point, slices and surfaces in `fg view`. Freeform faces (B-spline surfaces and
> surfaces of revolution and extrusion) are read too (`docs/reports/FREEFORM.md`). So are solids that
> touch themselves along an edge, and coil springs whose turns overlap, which count as one body.
> `fg simulate` and a Python package [[SIMULATE|run many toolpaths]] against a part and
> its fixture. `fg fingerprint` writes a part's field as an
> equation and a short code (`docs/reports/FINGERPRINT.md`) that stay the same when the part is moved
> or turned.

Open in VS Code: [README.md:13](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:13)
<!-- context:end -->

## Connections
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168