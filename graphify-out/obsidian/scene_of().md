---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Community 75"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_75
---

# scene_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:42)

```cpp
ScenePtr scene_of(const std::string& file) {
  return fg::api::build_scene(import_step(file), fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[ScenePtr_3]] - `references` [EXTRACTED]
- [[TEST()_41]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[string_111]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_75