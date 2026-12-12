---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:39)

```cpp
// One test model: the solid, its twin and points on its faces.
struct Solid {
  std::string file;
  fg::io::ImportResult result;
  const fg::brep::Model* model = nullptr;
  std::shared_ptr<const FaceSet> set;
  fg::Diagnostics diagnostics;
  FaceCloud cloud;
};
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceCloud]] - `references` [EXTRACTED]
- [[FaceSet_20]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model_30]] - `references` [EXTRACTED]
- [[both()_1]] - `references` [EXTRACTED]
- [[cloud_3]] - `defines` [EXTRACTED]
- [[diagnostics_5]] - `defines` [EXTRACTED]
- [[file_4]] - `defines` [EXTRACTED]
- [[load()_2]] - `references` [EXTRACTED]
- [[model_31]] - `defines` [EXTRACTED]
- [[result_4]] - `defines` [EXTRACTED]
- [[set_9]] - `defines` [EXTRACTED]
- [[shared_ptr_47]] - `references` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts