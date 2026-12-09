---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::up` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:94)

```cpp
  static float up(double x) {
    return std::nextafter(static_cast<float>(x), std::numeric_limits<float>::infinity());
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_12]] - `calls` [EXTRACTED]
- [[dot-cut()]] - `calls` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210