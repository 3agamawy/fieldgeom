---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Edge Tessellation"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# face_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:45)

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
- [[node_text()]] - `calls` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation