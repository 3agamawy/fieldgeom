---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 282"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_282
---

# Range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::Range` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:81)

```cpp
  // A product of two derivatives: its value in the middle, the most it can differ from that, and
  // how much of that goes with s and with t.
  struct Range {
    double middle = 0.0;
    double off = 0.0;
    double with[2] = {0.0, 0.0};
  };
```
<!-- context:end -->

## Connections
- [[dot-product()_1]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `contains` [EXTRACTED]
- [[middle_1]] - `defines` [EXTRACTED]
- [[off_5]] - `defines` [EXTRACTED]
- [[with_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_282