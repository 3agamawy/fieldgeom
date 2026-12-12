---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 100"
location: "L421"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_100
---

# patch_from_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:421](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:421)

```cpp
std::optional<eval::PatchId> patch_from_json(const JsonValue& value) {
  if (value.type != JsonValue::Type::Object) return std::nullopt;
  const JsonValue* id = value.get("id");
  if (id == nullptr || id->type != JsonValue::Type::String) return std::nullopt;
  const std::optional<eval::PatchId> patch = patch_from_text(id->text);
  if (!patch.has_value()) return std::nullopt;
  const auto agrees = [&](std::string_view name, std::uint64_t is) {
    const JsonValue* v = value.get(name);
    return v == nullptr || (v->type == JsonValue::Type::Number && v->is_count && v->count == is);
  };
  if (const JsonValue* role = value.get("role")) {
    if (role->type != JsonValue::Type::String || role->text != role_name(patch->role())) {
      return std::nullopt;
    }
  }
  if (!agrees("op_id", patch->op_id()) || !agrees("parent_a", patch->parent_a()) ||
      !agrees("parent_b", patch->parent_b())) {
    return std::nullopt;
  }
  return patch;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[optional_1]] - `references` [EXTRACTED]
- [[patch_from_text()]] - `calls` [INFERRED]
- [[role_name()]] - `calls` [INFERRED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_100