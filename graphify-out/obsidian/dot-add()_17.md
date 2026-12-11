---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L362"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::add` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:362](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:362)

```text
  // One more piece of memory behind the addresses. False: there is no room for it.
  bool add(Range& r, std::size_t bytes) {
    if (bytes > room() || bytes > r.addresses - r.bytes) {
      return false;
    }
    CUmemGenericAllocationHandle handle = 0;
    if (driver_.create(&handle, bytes, &driver_.kind, 0) != CUDA_SUCCESS) {
      return false;
    }
    const CUdeviceptr at = r.at + r.bytes;
    if (driver_.map(at, bytes, 0, handle, 0) != CUDA_SUCCESS) {
      driver_.release(handle);
      return false;
    }
    CUmemAccessDesc access{};
    access.location = driver_.kind.location;
    access.flags = CU_MEM_ACCESS_FLAGS_PROT_READWRITE;
    if (driver_.access(at, bytes, &access, 1) != CUDA_SUCCESS) {
      driver_.unmap(at, bytes);
      driver_.release(handle);
      return false;
    }
    r.pieces.emplace_back(handle, bytes);
    r.bytes += bytes;
    live_ += bytes;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-room()_4]] - `calls` [EXTRACTED]
- [[dot-stretch()_2]] - `calls` [EXTRACTED]
- [[Driver]] - `references` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[Range_1]] - `references` [EXTRACTED]
- [[size_t_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89