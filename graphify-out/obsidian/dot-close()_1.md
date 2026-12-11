---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L339"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .close()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::close` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:339](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:339)

```text
  void close(Range& r) {
    cudaDeviceSynchronize();  // nothing may still be reading it
    CUdeviceptr at = r.at;
    for (const auto& [handle, bytes] : r.pieces) {
      driver_.unmap(at, bytes);
      driver_.release(handle);
      at += bytes;
    }
    driver_.unreserve(r.at, r.addresses);
    live_ -= r.bytes;
    r = {};
  }
```
<!-- context:end -->

## Connections
- [[dot-drop()_1]] - `calls` [INFERRED]
- [[Driver]] - `references` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[Range_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89