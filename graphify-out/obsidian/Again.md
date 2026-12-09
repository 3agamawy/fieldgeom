---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# Again

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Again` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:210](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:210)

```text
// What the first run could not answer, for a second one with brick_fine.h.
struct Again {
  unsigned* list;
  unsigned* count;

  __device__ void add(unsigned i) const { list[atomicAdd(count, 1U)] = i; }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_13]] - `method` [EXTRACTED]
- [[dot-none_again()]] - `references` [EXTRACTED]
- [[ask()_4]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[count_13]] - `defines` [EXTRACTED]
- [[list_4]] - `defines` [EXTRACTED]
- [[look_at_designs()]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82