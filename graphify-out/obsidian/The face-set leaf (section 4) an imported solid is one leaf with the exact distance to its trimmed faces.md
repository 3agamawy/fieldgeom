---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L236"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** An imported solid is EXACT on both sides, unlike a Boolean expression of primitives

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **4. Imported B-rep: the face-set leaf**
>
> **4.1 What is imported, and what is deliberately not built**
>
> The STEP reader (P1) turns a file into neutral, read-only B-rep data. The engine never modifies a
> B-rep. There are no B-rep Booleans, no healing and no fillets. The data is used to answer three
> questions only: where is the closest point of this face, is this surface point inside the face's
> boundary, and which faces meet at this edge or vertex.
>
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
>
> Every item keeps the id and type of the STEP entity it came from, so a diagnostic or a picked face
> can always be traced to a line of the file.
>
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
> *… 283 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:236](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:236)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[Considered and not taken converting a B-rep to a Boolean expression]] - `conceptually_related_to` [INFERRED]
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[Freeform faces (P5) certified branch-and-bound over the parameter domain, after Snyder 1992]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [INFERRED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `references` [EXTRACTED]
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `references` [EXTRACTED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - `semantically_similar_to` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [EXTRACTED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]
- [[What the tests must show before the face set is relied on (section 4.11)]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity