---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L313"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.2 Distance to one trimmed face
> | Surface | Foot points for a general `p` | Special positions of `p` |
> |---|---|---|
> | Plane | 1 | none |
> | Sphere | 2 (near side and far side) | at the centre: every point |
> | Cylinder | 2 (near side and far side, at the height of `p`) | on the axis: a whole circle |
> | Cone | up to 2 (one per straight line of the cone in the plane through `p` and the axis), and the apex | on the axis: whole circles |
> | Torus (ring) | 4 (two on each circular cross-section in the plane through `p` and the axis) | on the axis: whole circles. On the centre line of the tube: a whole cross-section circle |

Open in VS Code: [docs/ARCHITECTURE.md:313](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:313)
<!-- context:end -->

## Connections
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - `references` [EXTRACTED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_168