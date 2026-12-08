---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L282"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Distance to one trimmed face: the interior term (foot points) and the boundary term (edges)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.2 Distance to one trimmed face**
>
> The unsigned distance from a point `p` to the solid's boundary is the smallest distance to any of
> its faces. One face `F` is a region of a surface `S`, bounded by loops of edges. The closest point
> of `F` is either in the interior of the face or on its boundary. If it is in the interior, the line
> from it to `p` is perpendicular to `S` there. Such a point is called a foot point. So:
>
> ```
> distance(p, F) = the smaller of
>     |p - q|  for each foot point q of S that lies inside F          (interior term)
>     distance from p to each boundary edge of F                      (boundary term)
> ```
>
> The foot points of the five analytic surfaces have closed forms:
>
> | Surface | Foot points for a general `p` | Special positions of `p` |
> |---|---|---|
> | Plane | 1 | none |
> | Sphere | 2 (near side and far side) | at the centre: every point |
> | Cylinder | 2 (near side and far side, at the height of `p`) | on the axis: a whole circle |
> | Cone | up to 2 (one per straight line of the cone in the plane through `p` and the axis), and the apex | on the axis: whole circles |
> | Torus (ring) | 4 (two on each circular cross-section in the plane through `p` and the axis) | on the axis: whole circles. On the centre line of the tube: a whole cross-section circle |
>
> Only some of these can be closest points, but all are tested. An extra candidate that passes the
> in-trim test of section 4.3 is a real point of the face, so it can never make the result too small.
>
> At a special position the foot points form a connected family, all at the same distance. One
> representative is tested. If it is outside the face while another member is inside, the family
> crosses the boundary of the face, and the crossing point is at the same distance and is found by
> the boundary term. (My own argument.)
>
> The boundary term needs the closest point on each edge curve:
>
> | Edge curve | Method |
> |---|---|
> | Line segment | closed form |
> | Circular arc | closed form: the nearest point of the full circle if it lies on the arc, otherwise the nearer end. Exact, because the distance grows steadily with the angle away from the nearest point |
> | Elliptical arc | the stationary points are the roots of a quartic. They are isolated with interval arithmetic inside the arc's range, and the width of each isolating interval is added to the error bound |
> | B-spline curve, hyperbola, parabola (part 2d) | the stretch of the edge is cut into Bezier pieces with boxes for control points (`brep/bezier.h`). The stationary points of the distance on a piece are roots of a polynomial, enclosed with interval arithmetic by subdivision. The width of each enclosure is added to the error bound |
> | Other curves | the face is bound-only (section 4.6) |
>
> Both terms use points that are really on the face, so the result is never below the true distance.
> The true closest point is always among the candidates, so it is never above it either, apart from
> rounding and the two terms that sections 4.3 and 4.5 add to the error bound. This is my own
> derivation. The tests in section 4.11 are what make it usable.
>

Open in VS Code: [docs/ARCHITECTURE.md:283](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:283)
<!-- context:end -->

## Connections
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - `references` [EXTRACTED]
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - `references` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293