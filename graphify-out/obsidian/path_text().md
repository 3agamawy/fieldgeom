---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Shell Data"
location: "L298"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# path_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:298](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:298)

```cpp
std::string path_text(const Scene& scene, const PatchInfo& info) {
  std::string out;
  for (const std::uint32_t index : info.path) {
    const io::Occurrence& o = occurrence(scene, index);
    if (!out.empty()) out += '/';
    out += o.name.empty() ? "#" + std::to_string(o.source.entity_id) : o.name;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[PatchInfo]] - `references` [EXTRACTED]
- [[Scene_11]] - `references` [EXTRACTED]
- [[occurrence()]] - `calls` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[string_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data