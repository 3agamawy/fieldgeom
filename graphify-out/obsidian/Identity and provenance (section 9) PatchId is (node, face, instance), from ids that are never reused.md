---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L888"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# Identity and provenance (section 9): PatchId is (node, face, instance), from ids that are never reused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.2 Pruning rule
> For a min node over a region, child `j` is dropped when its lower bound over the region is strictly
> greater than the smallest upper bound among the children. For a max node, the mirror rule. A
> dropped child can never win anywhere in the region, not even on a tie, so evaluating the pruned
> program gives the same value, the same winner and the same patch id as evaluating the full one.
> This is the rule in Keeter 2020 applied to leaves. Barbier 2025 arrives at the same rule from
> values at the cell centre and confirms that the pruned tree is value-preserving.

Open in VS Code: [docs/ARCHITECTURE.md:888](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:888)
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

#graphify/rationale #graphify/EXTRACTED #community/Community_168