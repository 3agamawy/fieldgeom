---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::take` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:162](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:162)

```text
  // Taking memory from the card is slow, so small pieces are kept for the next one who asks.
  // `bytes`: what is wanted, and then what was given. `least`: what will do. Never more in all than
  // the limit: the pieces that are kept count too.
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
    if (bytes <= room() && cudaMalloc(&p, bytes) == cudaSuccess) {
      live_ += bytes;
      return p;
    }
    empty();
    bytes = rounded(least);
    if (bytes > room()) {
      fail(kUsedUp);
      return nullptr;
    }
    check(cudaMalloc(&p, bytes));
    if (!ok()) {
      return nullptr;
    }
    live_ += bytes;
    return p;
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [EXTRACTED]
- [[dot-empty()_1]] - `calls` [EXTRACTED]
- [[dot-fail()_6]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-room()_4]] - `calls` [EXTRACTED]
- [[dot-rounded()_1]] - `calls` [EXTRACTED]
- [[dot-take()_4]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131