---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 74"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:48)

```cpp
// One test model with everything the tests compare it against. Built once.
struct Loaded {
  std::string file;
  fg::io::ImportResult result;
  const fg::brep::Model* model = nullptr;
  double tolerance = 0.0;
  std::shared_ptr<const FaceSet> set;
  fg::Diagnostics diagnostics;
  Twin twin;
  std::shared_ptr<const fg::compile::Program> program;  // the twin, compiled
  FaceCloud cloud;
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceCloud]] - `references` [EXTRACTED]
- [[FaceSet_19]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model_28]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[at()_4]] - `references` [EXTRACTED]
- [[box_20]] - `defines` [EXTRACTED]
- [[cloud_3]] - `defines` [EXTRACTED]
- [[diagnostics_6]] - `defines` [EXTRACTED]
- [[expect_honest()]] - `references` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[file_5]] - `defines` [EXTRACTED]
- [[loaded()_1]] - `references` [EXTRACTED]
- [[model_29]] - `defines` [EXTRACTED]
- [[program_8]] - `defines` [EXTRACTED]
- [[result_7]] - `defines` [EXTRACTED]
- [[set_8]] - `defines` [EXTRACTED]
- [[shared_ptr_33]] - `references` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[tolerance_5]] - `defines` [EXTRACTED]
- [[twin_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74