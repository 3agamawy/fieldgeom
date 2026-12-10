---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 204"
location: "L735"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_204
---

# Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 5. From graph to program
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

#graphify/concept #graphify/INFERRED #community/Community_204