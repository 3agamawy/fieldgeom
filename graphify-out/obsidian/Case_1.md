---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# Case

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:112](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:112)

```cpp
// One model with everything the tests compare it against. Built once.
struct Case {
  std::string name;
  bool rewritten = false;
  fg::brep::Model model;
  double tolerance = 0.0;
  std::shared_ptr<const FaceSet> set;
  fg::Diagnostics diagnostics;
  Twin twin;
  std::shared_ptr<const fg::compile::Program> program;
  FaceCloud cloud;
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceCloud]] - `references` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[Model_8]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[at()_1]] - `references` [EXTRACTED]
- [[box_7]] - `defines` [EXTRACTED]
- [[cases()]] - `references` [EXTRACTED]
- [[cloud_1]] - `defines` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[diagnostics_1]] - `defines` [EXTRACTED]
- [[make_case()]] - `references` [EXTRACTED]
- [[model_7]] - `defines` [EXTRACTED]
- [[name_20]] - `defines` [EXTRACTED]
- [[program_1]] - `defines` [EXTRACTED]
- [[rewritten]] - `defines` [EXTRACTED]
- [[set_1]] - `defines` [EXTRACTED]
- [[shared_ptr_7]] - `references` [EXTRACTED]
- [[string_35]] - `references` [EXTRACTED]
- [[tolerance_1]] - `defines` [EXTRACTED]
- [[twin_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34