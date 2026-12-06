---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L859"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Identity and provenance (section 9): PatchId is (node, face, instance), from ids that are never reused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> 1. **Distance quality is tracked per side.** Each node declares, separately for outside and inside,
>    whether its value is the EXACT distance, a LOWER BOUND on it, or UNKNOWN (section 3.2).
> 2. **A result is upgraded from "bound-only" to "certified" by a witness check**, and only then
>    (section 6.2).
> 3. **The tape is made of whole leaves, not arithmetic.** One instruction evaluates one primitive,
>    one imported solid or one sweep, so identity, closest points and tight ranges stay attached
>    (section 5).
> 4. **Culling is value-preserving.** Something is dropped from a region only when bounds prove it
>    can never be the winner there, so results with and without the cache are identical
>    (sections 4.7 and 7.2).
> 5. **The CPU reference evaluates enclosures.** Every value is computed with outward-rounded
>    interval arithmetic, so the error bound it reports is rigorous (section 6.4).
> 6. **Identity is a triple** (node, face, instance) built from ids that are never reused
>    (section 9).
> 7. **Three things sit behind interfaces from the start**: the spatial structure, the sweep method
>    and the compute backend (sections 7, 8, 11).

Open in VS Code: [docs/ARCHITECTURE.md:58](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:58)
<!-- context:end -->

## Connections
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - `references` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Every answer names the STEP face that produced it]] - `references` [INFERRED]
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Not given yet a stable face name across re-imports, and names for the pieces of a split face]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping