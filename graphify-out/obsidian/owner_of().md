---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L341"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# owner_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:341](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:341)

```cpp
Owner owner_of(const Features& features, const Graph& graph, const FaceOrigin& face) {
  for (const Feature& f : features.list) {
    for (const FaceName& n : f.faces) {
      if (n.origin == face) {
        return {f.id, n.role, n.number};
      }
    }
  }
  for (const Feature& f : features.list) {
    for (const NodeId maker : f.makers) {
      if (reaches(graph, maker, face.node)) {
        return {f.id, {}, 0};
      }
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[FaceOrigin]] - `references` [EXTRACTED]
- [[Features_6]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Owner]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[reaches()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers