---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L718"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 5. From graph to program
> ```cpp
> namespace fg::compile {
>
> enum class LeafKind : std::uint8_t { Plane, Sphere, Box, Cylinder, Capsule, Cone, Torus,
>                                      Revolve, FaceSet, Sweep };
>
> struct Leaf {                 // one primitive, one imported solid or one sweep, ready to evaluate
>   LeafKind kind;
>   RigidTransform world_to_local;      // every transform above the leaf, composed in float64
>   double scale;                       // uniform scale above the leaf, 1 if none
>   std::array<double, 8> params;       // primitives: in the leaf's own frame
>   std::uint32_t resource;             // FaceSet: index into Program::face_sets
>   graph::NodeId source;               // for identity
>   std::uint32_t instance;             // index into Program::instances (section 9)
>   Box3 bounds;                        // where the leaf's surface can be
> };
>
> enum class Op : std::uint8_t { Leaf, Min, Max, Neg, Offset, MinRange, MaxRange };
> struct Instr { Op op; std::uint32_t a, b; double c; };   // operands index earlier results or leaves
>
> struct Program {
>   std::vector<Leaf> leaves;
>   std::vector<Instr> tape;            // postfix order, last instruction is the root
>   std::vector<std::shared_ptr<const brep::FaceSet>> face_sets;   // shared between instances
>   std::vector<InstanceInfo> instances;
>   DistanceClass root_class;
> };
> struct ProgramRef { std::uint32_t id; };   // a pruned sub-program stored in the cache
>
> // The whole leaf interface. Every leaf kind provides exactly these two functions.
> struct LeafSample { Interval value; Vec3 gradient; Vec3 closest; std::uint32_t face; };
> LeafSample leaf_eval(const Program&, std::uint32_t leaf, const Vec3& p);
> Interval   leaf_range(const Program&, std::uint32_t leaf, const Box3& box);
>
> }  // namespace fg::compile
> ```

Open in VS Code: [docs/ARCHITECTURE.md:718](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:718)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `cites` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168