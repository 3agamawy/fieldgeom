---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L735"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_168
---

# Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals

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

Open in VS Code: [docs/ARCHITECTURE.md:735](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:735)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [INFERRED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `semantically_similar_to` [INFERRED]
- [[N4 the CPU reference evaluates points as degenerate intervals]] - `semantically_similar_to` [INFERRED]
- [[N5 kernels use only correctly rounded operations]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_168