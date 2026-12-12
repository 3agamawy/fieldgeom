---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 136"
location: "L1114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# short_of_memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1114](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1114)

```text
bool short_of_memory(const std::string& why) {
  return why == OnCard::kUsedUp || why == cudaGetErrorString(cudaErrorMemoryAllocation);
}
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136