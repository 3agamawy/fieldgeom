---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# Solids

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Solids` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:192](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:192)

```text
// The solids of a kernel. One that is where it was read comes with the call, which is quicker
// than reading it from a list, and all the code for places falls away.
struct Solids {
  View alone;
  const Placed* list;
  unsigned count;
};
```
<!-- context:end -->

## Connections
- [[dot-solids()_1]] - `references` [EXTRACTED]
- [[Placed_3]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[alone]] - `defines` [EXTRACTED]
- [[ask()]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[count_1]] - `defines` [EXTRACTED]
- [[list_1]] - `defines` [EXTRACTED]
- [[only()]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104