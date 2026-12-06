---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L583"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# One interface for every leaf: leaf_eval and leaf_range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** An imported solid goes through the same code paths as a sphere

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 5. From graph to program
> - **One interface for every leaf.** The evaluator, the cache, the witness check and the queries use
>   only `leaf_eval` and `leaf_range`. An imported solid goes through the same code paths as a
>   sphere. This is the brief's requirement that a face set "support the same leaf interface as
>   primitives".

Open in VS Code: [docs/ARCHITECTURE.md:583](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:583)
<!-- context:end -->

## Connections
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics