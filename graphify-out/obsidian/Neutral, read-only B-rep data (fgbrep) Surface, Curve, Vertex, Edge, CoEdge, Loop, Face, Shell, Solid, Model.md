---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L245"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.1 What is imported, and what is deliberately not built
> ```cpp
> namespace fg::brep {
>
> struct SourceRef { std::uint64_t entity_id; std::string_view entity_type; };   // "#1234", "ADVANCED_FACE"
>
> enum class SurfaceKind : std::uint8_t { Plane, Cylinder, Cone, Sphere, Torus,      // exact in P2
>                                         BSpline, Revolution, Extrusion,            // P5
>                                         Unsupported };
> enum class CurveKind : std::uint8_t { Line, Circle, Ellipse,                       // exact in P2
>                                       BSpline,                                     // P5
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

Open in VS Code: [docs/ARCHITECTURE.md:245](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:245)
<!-- context:end -->

## Connections
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [EXTRACTED]
- [[Model]] - `implements` [EXTRACTED]
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping