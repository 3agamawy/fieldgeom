---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# face_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:49)

```cpp
std::string face_text(const graph::Graph& g, const graph::FaceOrigin& f) {
  return "face " + std::to_string(f.face) + " of " + node_text(g, f.node);
}
```
<!-- context:end -->

## Connections
- [[FaceOrigin]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[node_text()_1]] - `calls` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[write_text()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53