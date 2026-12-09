---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 236"
location: "L915"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
---

# card_there()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:915](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:915)

```text
static bool card_there(int device, std::string& why) {
  if (device < 0 || device >= devices()) {
    why = devices() == 0 ? "no graphics card that runs CUDA was found"
                         : "there is no graphics card number " + std::to_string(device);
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[BrickEnginebuild()_1]] - `calls` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `calls` [EXTRACTED]
- [[BrickEngineempty()_1]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[devices()_1]] - `calls` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_236