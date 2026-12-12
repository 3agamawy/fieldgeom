---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 403"
location: "L288"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_403
---

# basic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:288](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:288)

```cpp
bool basic(graph::Kind kind) {
  return static_cast<int>(kind) <= static_cast<int>(graph::Kind::Torus);
}
```
<!-- context:end -->

## Connections
- [[Kind_34]] - `references` [EXTRACTED]
- [[design_face_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[side_name()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_403