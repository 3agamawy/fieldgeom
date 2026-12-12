---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L415"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Fallback and independent check: ray crossing parity; the generalized winding number is the replacement

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> **As built in part 2d: edges on B-spline curves, hyperbolas and parabolas** (`DECISIONS.md`, E1 to
> E12). Where a path's plane cuts such an edge is again a root of a polynomial on each Bezier piece.
> A crossing is counted only when it is certain: one simple root, strictly inside a piece. A place
> that is not certain is settled by the two ends of the stretch, whose sides of the plane give the
> parity of all crossings, or the path answers undecided and another path is tried. Two things
> changed with these edges:

Open in VS Code: [docs/ARCHITECTURE.md:415](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:415)
<!-- context:end -->

## Connections
- [[Barill et al. 2018 Fast Winding Numbers for Soups and Clouds]] - `conceptually_related_to` [INFERRED]
- [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]] - `references` [INFERRED]
- [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]] - `cites` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]] - `cites` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `cites` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_2