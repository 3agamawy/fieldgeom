---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# Solids

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Solids` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:237](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:237)

```text
// The solids of a kernel, and the designs or null. One that is where it was read comes with the call, which is quicker
// than reading it from a list, and all the code for places falls away.
struct Solids {
  View alone;
  const Placed* list;
  unsigned count;
  const Formula* designs;
};
```
<!-- context:end -->

## Connections
- [[dot-solids()_1]] - `references` [EXTRACTED]
- [[Formula_16]] - `references` [EXTRACTED]
- [[Placed_10]] - `references` [EXTRACTED]
- [[View_18]] - `references` [EXTRACTED]
- [[alone_1]] - `defines` [EXTRACTED]
- [[ask()_5]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[count_16]] - `defines` [EXTRACTED]
- [[designs_1]] - `defines` [EXTRACTED]
- [[list_6]] - `defines` [EXTRACTED]
- [[look_at_designs()]] - `references` [EXTRACTED]
- [[only()_1]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82