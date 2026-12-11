---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L684"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# The witness check: a bound becomes a certified distance when the siblings are tested at the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** If the check fails nothing is claimed and the status stays bound-only

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **5. From graph to program**
>
> `compile` turns a graph, a root and a set of parameter values into an immutable **program**:
>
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
>
> - **Leaf-level instructions.** Keeter's tapes are made of arithmetic operations, which is right for
>   arbitrary formulas. Ours are made of whole leaves, because the things the brief requires per
>   result (identity, closest point, distance class, error bound) are properties of leaves.
> - **One interface for every leaf.** The evaluator, the cache, the witness check and the queries use
>   only `leaf_eval` and `leaf_range`. An imported solid goes through the same code paths as a
>   sphere. This is the brief's requirement that a face set "support the same leaf interface as
>   primitives".
> - **Transforms are folded into leaves**, so evaluation never walks a transform stack. An assembly
>   with a thousand occurrences of one bolt is a thousand small leaves that share one face set.
> - **`MinRange` / `MaxRange`** take a contiguous run of leaves. An assembly is one `MinRange` over
>   its occurrences. A stock with 500,000 moves (Phase 2) is one `MinRange` over 500,000 sweep
>   leaves, and the cache stores, per region, the short list of indices that matter there. This is
>   Sullivan's per-cell reference list.
> - **Ties are broken by the lower leaf index**, and inside a face set by the lower face index. That
>   makes the winner, and therefore the patch id and gradient, deterministic.
> - A parameter edit recompiles. Comparing leaves by `source` id between the old and new program
>   gives the changed leaves, and the union of their old and new bounds is the region the cache must
>   rebuild.
>

Open in VS Code: [docs/ARCHITECTURE.md:685](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:685)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - `references` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `cites` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The witness check moves into P2]] - `references` [INFERRED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168