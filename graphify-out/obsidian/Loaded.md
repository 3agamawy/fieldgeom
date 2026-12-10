---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 282"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_282
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:50)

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
- [[FaceSet_6]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model_11]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[at()_1]] - `references` [EXTRACTED]
- [[box_13]] - `defines` [EXTRACTED]
- [[cloud_1]] - `defines` [EXTRACTED]
- [[diagnostics_2]] - `defines` [EXTRACTED]
- [[expect_honest()]] - `references` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[file_1]] - `defines` [EXTRACTED]
- [[loaded()]] - `references` [EXTRACTED]
- [[model_20]] - `defines` [EXTRACTED]
- [[program_6]] - `defines` [EXTRACTED]
- [[result_4]] - `defines` [EXTRACTED]
- [[set_3]] - `defines` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[string_68]] - `references` [EXTRACTED]
- [[tolerance_4]] - `defines` [EXTRACTED]
- [[twin_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_282