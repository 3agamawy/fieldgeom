---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 214"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# BrickEngine::create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:119)

```text
std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why) {
  int devices = 0;
  if (cudaGetDeviceCount(&devices) != cudaSuccess || devices == 0) {
    why = "no graphics card that runs CUDA was found";
    return nullptr;
  }
  auto engine = std::make_unique<Engine>();
  if (!engine->load(bricks, why)) {
    return nullptr;
  }
  return engine;
}
```
<!-- context:end -->

## Connections
- [[dot-load()_1]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]
- [[unique_ptr_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214