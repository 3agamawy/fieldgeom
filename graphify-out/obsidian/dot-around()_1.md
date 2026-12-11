---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 311"
location: "L325"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_311
---

# .around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::around` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:325](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:325)

```cpp
  static Box around(const std::vector<Box>& boxes, std::span<const std::uint32_t> some) {
    Box out = boxes[some[0]];
    for (const std::uint32_t i : some) {
      for (int k = 0; k < 3; ++k) {
        out.lo[k] = std::min(out.lo[k], boxes[i].lo[k]);
        out.hi[k] = std::max(out.hi[k], boxes[i].hi[k]);
      }
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_3]] - `calls` [EXTRACTED]
- [[Box_2]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[span_25]] - `references` [EXTRACTED]
- [[uint32_t_57]] - `references` [EXTRACTED]
- [[vector_121]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_311