---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Community 141"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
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
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model_5]] - `references` [EXTRACTED]
- [[both()]] - `references` [EXTRACTED]
- [[cloud_1]] - `defines` [EXTRACTED]
- [[diagnostics_1]] - `defines` [EXTRACTED]
- [[file_2]] - `defines` [EXTRACTED]
- [[load()_1]] - `references` [EXTRACTED]
- [[model_6]] - `defines` [EXTRACTED]
- [[result_1]] - `defines` [EXTRACTED]
- [[set_1]] - `defines` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[string_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141