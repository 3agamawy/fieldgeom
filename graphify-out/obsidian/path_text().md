---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 183"
location: "L394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# path_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:394](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:394)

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
- [[Scene_26]] - `references` [EXTRACTED]
- [[occurrence()]] - `calls` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183