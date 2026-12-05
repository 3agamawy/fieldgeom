---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L174"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph
> **3.2 Distance classes**
>
> ```cpp
> enum class DistanceKind : std::uint8_t { Exact, LowerBound, Unknown };
> struct DistanceClass {
>   DistanceKind outside, inside;
>   double lipschitz;     // the field changes by at most this much per mm; 1 for Exact and LowerBound
>   bool complete;        // false when part of the boundary is known only by a bounding volume (4.6)
> };
> ```
>
> Definitions, for a node with field `f`, solid `S = {f <= 0}` and true signed distance `d`:
>
> - **EXACT** on a side: `f = d` there.
> - **LOWER BOUND** on a side: `f` has the sign of `d` and `|f| <= |d|`. The surface is where it
>   should be. Distances away from it may be underestimated, never overestimated.
> - **UNKNOWN**: only the sign is meaningful. If the node declares a finite `lipschitz` value `L`,
>   then `f / L` is a LOWER BOUND, so the node can still be culled and ray cast.
>
> Composition rules ("weaker" picks the weaker of two kinds; E, L, U abbreviate the kinds):
>
> | Node | Outside | Inside | Why |
> |---|---|---|---|
> | The seven primitives, revolved exact profile | E | E | closed-form distance |
> | Imported face set: valid closed shell, every face of a kind the kernel evaluates exactly | E | E | distance to the nearest boundary point, sign from the solid (section 4) |
> | Imported face set with bound-only faces or a failed shell check | L | L, `complete` = false | the magnitude is still a lower bound. The sign is certified only where the per-query result says so (section 4.6) |
> | Rigid transform of A | A.outside | A.inside | isometry |
> | Uniform scale of A by `s` | A.outside | A.inside | the value is multiplied by `s` (Hart 1996) |
> | Complement of A | A.inside | A.outside | sign flip swaps the sides |
> | Union (min) of A, B, including an assembly of instances | weaker(A.out, B.out) | L at best | distance to a union is the smaller distance; inside, min only gives the deeper penetration |
> | Intersection (max) of A, B | L at best | weaker(A.in, B.in) | mirror image of union |
> | Difference A - B | L at best | weaker(A.in, B.out) | it is A intersected with the complement of B |
> | Offset growing A by r | A.outside | L at best | exact only beyond the offset surface (Bálint 2019, confirmed independently) |
> | Offset shrinking A by r | L at best | A.inside | mirror image |
> | Sweep of an exact tool (Phase 2) | E | L | minimum over the motion of exact distances; inside it is the deepest penetration |
> | Smooth union (M7) | L | L | the kernel must be shown to keep the rate of change at most 1 |
> | R-function Boolean (M7) | U | U | `lipschitz` = (2 + sqrt 2) x the larger child value (my derivation, to be tested) |
> | Warp, non-uniform scale (M7) | U | U | `lipschitz` declared by the node, or infinite |
> | Redistance of A (M7) | E | E | recomputes the true distance by a certified closest-point search, at a cost |
>
> "L at best" means L if the children are at least L, otherwise U.
>
> Consequences that matter immediately:
>
> - **An imported solid is EXACT on both sides**, like a primitive and unlike a Boolean expression of
>   primitives. That is the reason for importing it as one leaf (section 4).
> - **An offset of a field that is only a lower bound on the relevant side produces the wrong
>   shape**, not just wrong distances. `validate` rejects it and names the fix (a `Redistance` node,
>   or restructuring). The same rule covers shells and offset-based fillets in M7. `validate` also
>   rejects a node with `complete` = false as the input of any operation that needs a true shape,
>   and names the faces responsible.
> - **Stock = base - union of sweeps (Phase 2) has an EXACT inside and a LOWER BOUND outside.** "How
>   much material is left at this point" is exact with no extra work. "How far is this point in the
>   air from the material" is a bound near cusps and is exact wherever the witness check succeeds.
>
> The table is covered by the P2 property tests: declared-EXACT sides are compared with brute-force
> distances, declared-LOWER-BOUND sides are attacked with counterexample searches, and a known crease
> case checks that the classifier does not claim EXACT where it is not. Hart 1996 and Barbier 2025,
> read in the second pass, agree with the rules for union, intersection, complement and difference.
> The per-side tracking is my own derivation.
>
> *… 1 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:174](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:174)
<!-- context:end -->

## Connections
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `references` [EXTRACTED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `references` [INFERRED]
- [[Field graph (section 3) nodes, parameters and ids]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `conceptually_related_to` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `conceptually_related_to` [EXTRACTED]
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics