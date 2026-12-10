---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L934"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# short_of_memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:934](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:934)

```text
bool short_of_memory(const std::string& why) {
  return why == OnCard::kUsedUp || why == cudaGetErrorString(cudaErrorMemoryAllocation);
}
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131