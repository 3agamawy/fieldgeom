---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L194"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Composition rules for distance classes: union, intersection, difference, offset, sweep

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.1 Nodes, parameters and ids
> ```cpp
> namespace fg::graph {
>
> struct NodeId     { std::uint64_t v; };   // assigned at creation, never reused, serialized
> struct ParamId    { std::uint64_t v; };
> struct ResourceId { std::array<std::uint8_t, 32> hash; };   // content hash of an immutable blob
> using Scalar = std::variant<double, ParamId>;   // a literal or a named parameter (expressions: M7)
>
> enum class Kind {
>   Plane, Sphere, Box, Cylinder, Capsule, Cone, Torus,      // primitives
>   Profile2D, Revolve,                                       // revolved 2D profile (tools)
>   FaceSet,                                                  // one imported solid (section 4)
>   Transform, Scale,                                         // rigid; uniform scale
>   Union, Intersection, Difference, Complement, Offset,      // hard Booleans and offsets
>   Sweep,                                                    // tool + motion (Phase 2)
>   // reserved for M7: Extrude, SmoothUnion, RUnion, Shell, Pattern, Redistance, Warp
> };
>
> struct Node {
>   NodeId id;
>   Kind kind;
>   std::string name;               // optional, user-facing
>   std::vector<NodeId> inputs;
>   std::vector<Scalar> args;
>   std::vector<ResourceId> resources;   // FaceSet: the imported solid's data
>   bool suppressed = false;        // reserved for feature history (M7)
> };
>
> class Graph {                     // a value: an edit returns a new version, old versions stay valid
>  public:
>   NodeId add(Kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
>              std::string_view name = {});
>   ParamId add_param(std::string_view name, double value);
>   Graph with_param(ParamId, double value) const;     // parameter edit
>   Graph with_node(const Node&) const;                // structural edit, id preserved
>   const Node& node(NodeId) const;
>   DistanceClass classify(NodeId) const;              // section 3.2
>   std::vector<Diagnostic> validate(NodeId root) const;
> };
>
> std::string to_canonical_json(const Graph&);         // deterministic, versioned (section 14)
> GraphDiff diff(const Graph& before, const Graph& after);   // by stable id
>
> }  // namespace fg::graph
> ```

Open in VS Code: [docs/ARCHITECTURE.md:149](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:149)
<!-- context:end -->

## Connections
- [[An offset of a field that is only a lower bound gives the wrong shape, so validate rejects it]] - `references` [EXTRACTED]
- [[Bálint, Valasek, Gergó 2019 Operations on Signed Distance Functions]] - `cites` [EXTRACTED]
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `references` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `cites` [EXTRACTED]
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - `references` [INFERRED]
- [[Shapiro 2007 Semi-Analytic Geometry with R-Functions]] - `conceptually_related_to` [EXTRACTED]
- [[Stock = base minus the union of sweeps exact inside, lower bound outside]] - `references` [EXTRACTED]
- [[Wang et al. 2024 Implicit Swept Volume SDF]] - `conceptually_related_to` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_2