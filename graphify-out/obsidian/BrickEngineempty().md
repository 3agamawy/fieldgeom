---
source_file: "src/gpu/brick_engine_none.cpp"
type: "code"
community: "Community 202"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# BrickEngine::empty()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::empty` · in [[brick_engine_none.cpp]] · [src/gpu/brick_engine_none.cpp:16](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp:16)

```cpp
std::unique_ptr<BrickEngine> BrickEngine::empty(std::string& why, int) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[brick_engine_none.cpp]] - `contains` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]
- [[unique_ptr_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202