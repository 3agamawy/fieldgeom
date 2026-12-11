---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 119"
location: "L982"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_119
---

# As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 10. Queries
> As built in step 2 (`include/fieldgeom/query/query.h`): `probe`, `closest_point`, `slice_points`
> and `slice` exist, and they take the compiled `compile::Program`. The `Scene` of the sketch below
> arrives with the spatial index in P3. `closest_point` gives a point only where the witness check
> certifies it (`found`), because the search behind the rest is not built yet. `fg probe` and the
> slices of `fg view` are clients of these, and a slice sample is bit for bit the probe at its point.

Open in VS Code: [docs/ARCHITECTURE.md:1098](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1098)
<!-- context:end -->

## Connections
- [[F10 queries take the compiled program, not a scene object]] - `references` [INFERRED]
- [[probe()]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_119