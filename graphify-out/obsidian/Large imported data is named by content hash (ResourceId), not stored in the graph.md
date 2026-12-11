---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 237"
location: "L171"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_237
---

# Large imported data is named by content hash (ResourceId), not stored in the graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The graph stays small and readable as text, and revisions share one copy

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

Open in VS Code: [docs/ARCHITECTURE.md:171](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:171)
<!-- context:end -->

## Connections
- [[A project is saved as canonical JSON plus resources named by content hash]] - `references` [INFERRED]
- [[Field graph (section 3) nodes, parameters and ids]] - `references` [EXTRACTED]
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - `references` [INFERRED]
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - `semantically_similar_to` [INFERRED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_237