---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 175"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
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
- [[FaceSet_7]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model_11]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[at()_1]] - `references` [EXTRACTED]
- [[box_6]] - `defines` [EXTRACTED]
- [[cloud_1]] - `defines` [EXTRACTED]
- [[diagnostics_2]] - `defines` [EXTRACTED]
- [[expect_honest()]] - `references` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[file]] - `defines` [EXTRACTED]
- [[loaded()_1]] - `references` [EXTRACTED]
- [[model_12]] - `defines` [EXTRACTED]
- [[program_3]] - `defines` [EXTRACTED]
- [[result_2]] - `defines` [EXTRACTED]
- [[set_4]] - `defines` [EXTRACTED]
- [[shared_ptr_12]] - `references` [EXTRACTED]
- [[string_29]] - `references` [EXTRACTED]
- [[tolerance_2]] - `defines` [EXTRACTED]
- [[twin_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175