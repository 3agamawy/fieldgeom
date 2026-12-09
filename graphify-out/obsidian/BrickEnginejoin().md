---
source_file: "src/gpu/brick_engine_none.cpp"
type: "code"
community: "Community 202"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# BrickEngine::join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::join` · in [[brick_engine_none.cpp]] · [src/gpu/brick_engine_none.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp:20)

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
- [[Place_7]] - `references` [EXTRACTED]
- [[brick_engine_none.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_18]] - `references` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[string_38]] - `references` [EXTRACTED]
- [[unique_ptr_9]] - `references` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202