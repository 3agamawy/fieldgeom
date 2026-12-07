---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::take` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:131](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:131)

```text
  // Taking memory from the card is slow, so small pieces are kept for the next one who asks.
  // `bytes`: what is wanted, and then what was given. `least`: what will do.
  void* take(std::size_t& bytes, std::size_t least) {
    if (!ok()) {
      return nullptr;
    }
    bytes = rounded(bytes);
    const auto kept = kept_.find(bytes);
    if (kept != kept_.end()) {
      void* p = kept->second;
      kept_.erase(kept);
      return p;
    }
    void* p = nullptr;
    if (cudaMalloc(&p, bytes) == cudaSuccess) {
      return p;
    }
    empty();
    bytes = rounded(least);
    check(cudaMalloc(&p, bytes));
    return ok() ? p : nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [EXTRACTED]
- [[dot-empty()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[dot-take()_1]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190