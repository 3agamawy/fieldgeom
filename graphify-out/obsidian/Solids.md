---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# Solids

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Solids` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:194](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:194)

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
- [[Formula_2]] - `references` [EXTRACTED]
- [[Placed_4]] - `references` [EXTRACTED]
- [[View_3]] - `references` [EXTRACTED]
- [[alone]] - `defines` [EXTRACTED]
- [[ask()_1]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[count_4]] - `defines` [EXTRACTED]
- [[designs]] - `defines` [EXTRACTED]
- [[list_1]] - `defines` [EXTRACTED]
- [[only()]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132