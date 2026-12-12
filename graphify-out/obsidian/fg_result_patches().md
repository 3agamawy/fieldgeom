---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L295"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_result_patches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:295](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:295)

```cpp
// The provenance record of the nearest face, for each score.
FG_OUT void fg_result_patches(void* result, std::uint64_t* patches) {
  for (const api::MotionScore& m : static_cast<api::SimulationResult*>(result)->scores) {
    *patches++ = m.patch.bits;
  }
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_77]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85