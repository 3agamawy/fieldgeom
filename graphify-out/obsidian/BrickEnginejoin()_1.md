---
source_file: "src/gpu/brick_engine_none.cpp"
type: "code"
community: "Community 202"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# BrickEngine::join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::join` · in [[brick_engine_none.cpp]] · [src/gpu/brick_engine_none.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp:21)

```cpp
std::unique_ptr<BrickEngine> BrickEngine::join(std::vector<std::shared_ptr<BrickEngine>>,
                                               std::span<const Place>, std::string& why) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Place_6]] - `references` [EXTRACTED]
- [[brick_engine_none.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_23]] - `references` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]
- [[string_53]] - `references` [EXTRACTED]
- [[unique_ptr_5]] - `references` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202