---
source_file: "src/gpu/brick_engine_none.cpp"
type: "code"
community: "Community 202"
location: "L11"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# BrickEngine::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::build` · in [[brick_engine_none.cpp]] · [src/gpu/brick_engine_none.cpp:11](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp:11)

```cpp
std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables&, double&,
                                                std::string& why, int, std::size_t) {
  why = "built without the CUDA toolkit";
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Tables_3]] - `references` [EXTRACTED]
- [[brick_engine_none.cpp]] - `contains` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]
- [[string_41]] - `references` [EXTRACTED]
- [[unique_ptr_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202