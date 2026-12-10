---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 235"
location: "L389"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_235
---

# occurrence()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:389](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:389)

```cpp
const io::Occurrence& occurrence(const Scene& scene, std::uint32_t index) {
  const SceneOccurrence& o = scene.occurrences.at(index);
  return scene.import.assembly.components.at(o.parent).children.at(o.child);
}
```
<!-- context:end -->

## Connections
- [[path_text()]] - `calls` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_235