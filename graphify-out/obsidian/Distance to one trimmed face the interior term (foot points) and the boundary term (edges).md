---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L282"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Distance to one trimmed face: the interior term (foot points) and the boundary term (edges)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.1 What is imported, and what is deliberately not built
> ```cpp
> namespace fg::brep {
>
> struct SourceRef { std::uint64_t entity_id; std::string_view entity_type; };   // "#1234", "ADVANCED_FACE"
>
> enum class SurfaceKind : std::uint8_t { Plane, Cylinder, Cone, Sphere, Torus,      // exact in P2
>                                         BSpline, Revolution, Extrusion,            // 4.10
>                                         Unsupported };
> enum class CurveKind : std::uint8_t { Line, Circle, Ellipse,                       // exact in P2
>                                       BSpline,                                     // part 2d
>                                       Unsupported };
>
> struct Surface { SurfaceKind kind; Frame3 frame; std::array<double, 4> params; SourceRef source; };
> struct Curve   { CurveKind kind; Frame3 frame; std::array<double, 2> params; SourceRef source; };
> struct Vertex  { Vec3 point; SourceRef source; };
> struct Edge    { std::uint32_t curve, v0, v1; double t0, t1; bool same_sense; SourceRef source; };
> struct CoEdge  { std::uint32_t edge; bool reversed; };       // one use of an edge by a face
> struct Loop    { std::vector<CoEdge> coedges; };              // STEP orients it with the face on its left
> struct Face    { std::uint32_t surface; bool same_sense; std::vector<Loop> loops;
>                  std::string name; SourceRef source; };
> struct Shell   { std::vector<std::uint32_t> faces; bool closed; bool is_void; };
> struct Solid   { std::vector<Shell> shells; std::string name; SourceRef source; };
>
> struct Model {                      // one part, in millimetres, in its own frame
>   std::vector<Surface> surfaces;  std::vector<Curve> curves;  std::vector<Vertex> vertices;
>   std::vector<Edge> edges;        std::vector<Face> faces;    std::vector<Solid> solids;
> };
>
> class FaceSet;                      // one solid prepared for evaluation: checked topology, per-edge and
>                                     // per-vertex sign data, face hierarchy, measured tolerance
>
> }  // namespace fg::brep
> ```

Open in VS Code: [docs/ARCHITECTURE.md:282](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:282)
<!-- context:end -->

## Connections
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - `references` [EXTRACTED]
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - `references` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168