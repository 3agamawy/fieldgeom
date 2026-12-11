---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L613"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# One interface for every leaf: leaf_eval and leaf_range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** An imported solid goes through the same code paths as a sphere

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> **One kind of surface.** Every freeform surface is turned into a grid of Bezier patches, with
> weights where it has them. A B-spline surface is cut at its knots. A surface of linear extrusion is
> its profile times a line. A surface of revolution is four quarter arcs times its profile. All three
> are the same surface as the file's, up to rounding. An endless surface is cut at the box of the
> face's boundary. A profile that meets its axis is cut there.

Open in VS Code: [docs/ARCHITECTURE.md:613](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:613)
<!-- context:end -->

## Connections
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168