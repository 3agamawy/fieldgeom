---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::down` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:91](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:91)

```cpp
  static float down(double x) {
    return std::nextafter(static_cast<float>(x), -std::numeric_limits<float>::infinity());
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_12]] - `calls` [EXTRACTED]
- [[dot-cut()]] - `calls` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210