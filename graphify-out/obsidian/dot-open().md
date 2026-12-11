---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L303"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::open` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:303](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:303)

```text
  // Sets addresses aside. False: this GPU cannot do it.
  bool open(Range& r) {
    if (!asked_) {
      driver_ = Driver::of_this_gpu();
      asked_ = true;
    }
    if (driver_.step == 0) {
      return false;
    }
    r.addresses = driver_.total / driver_.step * driver_.step;
    if (driver_.reserve(&r.at, r.addresses, 0, 0, 0) != CUDA_SUCCESS) {
      r.at = 0;
      return false;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_5]] - `calls` [INFERRED]
- [[dot-of_this_gpu()]] - `calls` [EXTRACTED]
- [[Driver]] - `references` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[Range_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89