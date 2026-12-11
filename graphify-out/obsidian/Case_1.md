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
- [[FaceSet_15]] - `references` [EXTRACTED]
- [[Model_23]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[at()_3]] - `references` [EXTRACTED]
- [[box_18]] - `defines` [EXTRACTED]
- [[cases()_1]] - `references` [EXTRACTED]
- [[cloud_2]] - `defines` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[diagnostics_5]] - `defines` [EXTRACTED]
- [[make_case()]] - `references` [EXTRACTED]
- [[model_22]] - `defines` [EXTRACTED]
- [[name_27]] - `defines` [EXTRACTED]
- [[program_8]] - `defines` [EXTRACTED]
- [[rewritten]] - `defines` [EXTRACTED]
- [[set_6]] - `defines` [EXTRACTED]
- [[shared_ptr_26]] - `references` [EXTRACTED]
- [[string_83]] - `references` [EXTRACTED]
- [[tolerance_5]] - `defines` [EXTRACTED]
- [[twin_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34