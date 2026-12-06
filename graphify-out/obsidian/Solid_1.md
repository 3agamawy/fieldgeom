---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Parameter Value Kinds"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parameter_Value_Kinds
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
- [[FaceSet_7]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[both()_1]] - `references` [EXTRACTED]
- [[cloud_2]] - `defines` [EXTRACTED]
- [[diagnostics_5]] - `defines` [EXTRACTED]
- [[file_3]] - `defines` [EXTRACTED]
- [[load()_1]] - `references` [EXTRACTED]
- [[model_4]] - `defines` [EXTRACTED]
- [[result_3]] - `defines` [EXTRACTED]
- [[set_2]] - `defines` [EXTRACTED]
- [[shared_ptr_11]] - `references` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parameter_Value_Kinds