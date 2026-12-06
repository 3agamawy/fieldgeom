---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# Scratch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:128)

```cpp
// Scratch space, so that a batch does not allocate per point.
struct Scratch {
  std::vector<LeafSample> samples;
  std::vector<Slot> at_point;
  std::vector<Slot> over_box;
};
```
<!-- context:end -->

## Connections
- [[LeafSample]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]
- [[at_point]] - `defines` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[over_box]] - `defines` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[samples_2]] - `defines` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers