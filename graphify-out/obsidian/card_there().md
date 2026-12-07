---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L275"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# card_there()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:275](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:275)

```text
static bool card_there(std::string& why) {
  int devices = 0;
  if (cudaGetDeviceCount(&devices) != cudaSuccess || devices == 0) {
    why = "no graphics card that runs CUDA was found";
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[BrickEnginebuild()_1]] - `calls` [EXTRACTED]
- [[BrickEnginecreate()]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[string_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190