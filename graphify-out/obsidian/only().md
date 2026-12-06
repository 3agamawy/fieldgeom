---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Parameter Value Kinds"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parameter_Value_Kinds
---

# only()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:59)

```cpp
fg::compile::Resources only(const std::shared_ptr<const FaceSet>& set) {
  return [set](const ResourceId& id) {
    return id.hash == set->info().id ? set : std::shared_ptr<const FaceSet>();
  };
}
```
<!-- context:end -->

## Connections
- [[FaceSet_7]] - `references` [EXTRACTED]
- [[Resources_1]] - `references` [EXTRACTED]
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[both()_1]] - `calls` [EXTRACTED]
- [[shared_ptr_11]] - `references` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parameter_Value_Kinds