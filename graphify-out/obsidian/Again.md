---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# Again

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Again` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:205](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:205)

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
- [[dot-add()_6]] - `method` [EXTRACTED]
- [[dot-in_pieces()]] - `references` [EXTRACTED]
- [[dot-none_again()]] - `references` [EXTRACTED]
- [[ask()]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[count]] - `defines` [EXTRACTED]
- [[list]] - `defines` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104