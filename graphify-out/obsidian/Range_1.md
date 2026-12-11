---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# Range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Range` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:117](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:117)

```text
  // Memory that grows where it is: addresses for all the GPU has, with memory behind the first
  // `bytes` of them.
  struct Range {
    CUdeviceptr at = 0;  // 0: none
    std::size_t bytes = 0;
    std::size_t addresses = 0;
    std::vector<std::pair<CUmemGenericAllocationHandle, std::size_t>> pieces;
  };
```
<!-- context:end -->

## Connections
- [[dot-add()_16]] - `references` [EXTRACTED]
- [[dot-close()_1]] - `references` [EXTRACTED]
- [[dot-open()]] - `references` [EXTRACTED]
- [[dot-stretch()_2]] - `references` [EXTRACTED]
- [[Array]] - `references` [EXTRACTED]
- [[CUdeviceptr]] - `references` [EXTRACTED]
- [[CUmemGenericAllocationHandle]] - `references` [EXTRACTED]
- [[OnCard]] - `contains` [EXTRACTED]
- [[addresses]] - `defines` [EXTRACTED]
- [[at_30]] - `defines` [EXTRACTED]
- [[bytes_2]] - `defines` [EXTRACTED]
- [[pair_3]] - `references` [EXTRACTED]
- [[pieces_11]] - `defines` [EXTRACTED]
- [[size_t_56]] - `references` [EXTRACTED]
- [[vector_110]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89