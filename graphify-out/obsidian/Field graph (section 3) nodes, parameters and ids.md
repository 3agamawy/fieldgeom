---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L116"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Field graph (section 3): nodes, parameters and ids

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **3. Field graph**
>
> **3.1 Nodes, parameters and ids**
>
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
>
> The graph is a directed acyclic graph, so a sub-shape can be used more than once. An assembly is a
> union of `Transform` nodes over shared `FaceSet` nodes. All state is in the `Graph` value. There is
> no global registry.
>
> Large imported data is not stored inside the graph. A `FaceSet` node names its data by content
> hash, and the project keeps the blob (section 12.4). The graph stays small and readable as text, and
> two revisions that use the same solid share one copy.
>
> **3.2 Distance classes**
>
>
> *… 59 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:116](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:116)
<!-- context:end -->

## Connections
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `references` [EXTRACTED]
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Node kinds primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep]] - `references` [EXTRACTED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity