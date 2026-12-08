---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L718"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound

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

Open in VS Code: [docs/ARCHITECTURE.md:718](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:718)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `cites` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293