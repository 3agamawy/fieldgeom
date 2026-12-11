---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 151"
location: "L498"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_151
---

# As built in step 2: the volume of a bound-only face is one box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> A face is **exact-kind** when its surface, every one of its edge curves and its loop structure are
> of kinds the kernel evaluates exactly. In P2 that means the surfaces and curves of sections 4.2 and
> 4.3. Every other face is kept as a **bound-only face**: a certified bounding volume that contains
> the face, and nothing else. For a B-spline surface the volume comes from its control points. For an
> analytic surface with a B-spline edge it comes from the surface's own extent and the edge's control
> points.

Open in VS Code: [docs/ARCHITECTURE.md:498](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:498)
<!-- context:end -->

## Connections
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_151