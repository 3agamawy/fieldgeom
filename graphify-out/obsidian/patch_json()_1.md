---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 57"
location: "L410"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_57
---

# patch_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:410](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:410)

```cpp
void patch_json(const eval::PatchId& patch, JsonWriter& w) {
  const char* role = role_name(patch.role());
  w.begin_object(true);
  w.key("id").text(to_text(patch));
  w.key("role").text(role != nullptr ? role : "");
  w.key("op_id").count(patch.op_id());
  w.key("parent_a").count(patch.parent_a());
  w.key("parent_b").count(patch.parent_b());
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[dot-op_id()]] - `calls` [INFERRED]
- [[dot-parent_a()]] - `calls` [INFERRED]
- [[dot-parent_b()]] - `calls` [INFERRED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[role_name()]] - `calls` [INFERRED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[to_text()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_57