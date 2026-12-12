---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 375"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_375
---

# Primitive

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:108)

```cpp
struct Primitive {
  const char* name;
  Kind kind;
  std::vector<double> sizes;
  double reach;  // points are asked this far from its middle, in mm
  Onto onto;
};
```
<!-- context:end -->

## Connections
- [[Kind_31]] - `references` [EXTRACTED]
- [[Onto]] - `references` [EXTRACTED]
- [[kind_32]] - `defines` [EXTRACTED]
- [[name_36]] - `defines` [EXTRACTED]
- [[onto_1]] - `defines` [EXTRACTED]
- [[onto_itself()]] - `references` [EXTRACTED]
- [[primitives()]] - `references` [EXTRACTED]
- [[reach_8]] - `defines` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[sizes]] - `defines` [EXTRACTED]
- [[vector_118]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_375