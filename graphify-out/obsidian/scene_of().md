---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# scene_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:41)

```cpp
ScenePtr scene_of(const std::string& file) {
  return fg::api::build_scene(import_step(file), fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[ScenePtr]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[string_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data