---
source_file: "tests/recognise_test.cpp"
type: "code"
community: "Community 353"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# Read

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise_test.cpp]] · [tests/recognise_test.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:29)

```cpp
struct Read {
  std::shared_ptr<const fg::api::Scene> scene;
  RoundFeatures found;
  const fg::brep::FaceSet* set = nullptr;
};
```
<!-- context:end -->

## Connections
- [[FaceSet_18]] - `references` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[Scene_25]] - `references` [EXTRACTED]
- [[found_8]] - `defines` [EXTRACTED]
- [[read()_4]] - `references` [EXTRACTED]
- [[recognise_test.cpp]] - `contains` [EXTRACTED]
- [[scene_26]] - `defines` [EXTRACTED]
- [[set_8]] - `defines` [EXTRACTED]
- [[shared_ptr_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353