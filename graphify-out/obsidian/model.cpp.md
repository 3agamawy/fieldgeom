---
source_file: "src/brep/model.cpp"
type: "code"
community: "Library Sources and Version"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# model.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/model.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/model.cpp) · 58 lines

Recent commits:

- 2026-12-03 · `d081c52` · P1.1: core types, B-rep data model, byte sources

> [!abstract]- Full source (58 lines)
> ```cpp
> #include "fieldgeom/brep/model.h"
>
> namespace fg::brep {
>
> const char* to_string(SurfaceKind k) noexcept {
>   switch (k) {
>     case SurfaceKind::Plane:
>       return "plane";
>     case SurfaceKind::Cylinder:
>       return "cylinder";
>     case SurfaceKind::Cone:
>       return "cone";
>     case SurfaceKind::Sphere:
>       return "sphere";
>     case SurfaceKind::Torus:
>       return "torus";
>     case SurfaceKind::BSpline:
>       return "b_spline";
>     case SurfaceKind::Revolution:
>       return "revolution";
>     case SurfaceKind::Extrusion:
>       return "extrusion";
>     case SurfaceKind::Unsupported:
>       return "unsupported";
>   }
>   return "unknown";
> }
>
> const char* to_string(CurveKind k) noexcept {
>   switch (k) {
>     case CurveKind::Line:
>       return "line";
>     case CurveKind::Circle:
>       return "circle";
>     case CurveKind::Ellipse:
>       return "ellipse";
>     case CurveKind::BSpline:
>       return "b_spline";
>     case CurveKind::Unsupported:
>       return "unsupported";
>   }
>   return "unknown";
> }
>
> bool is_exact(const Model& m, const Face& f) noexcept {
>   if (!f.complete || f.surface >= m.surfaces.size()) return false;
>   if (!is_exact(m.surfaces[f.surface].kind)) return false;
>   for (const Loop& loop : f.loops) {
>     for (const CoEdge& ce : loop.coedges) {
>       if (ce.edge >= m.edges.size()) return false;
>       const Edge& e = m.edges[ce.edge];
>       if (e.curve >= m.curves.size() || !is_exact(m.curves[e.curve].kind)) return false;
>     }
>   }
>   return true;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[is_exact()_1]] - `contains` [EXTRACTED]
- [[model.h]] - `imports` [EXTRACTED]
- [[to_string()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version