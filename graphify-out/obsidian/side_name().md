---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 57"
location: "L292"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# side_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:292](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:292)

```cpp
std::string_view side_name(const graph::Node* node, std::uint32_t face) {
  if (node == nullptr || !basic(node->kind)) return "";
  return prim::face_name(static_cast<prim::Shape>(node->kind), face);
}
```
<!-- context:end -->

## Connections
- [[Node_23]] - `references` [EXTRACTED]
- [[basic()]] - `calls` [EXTRACTED]
- [[design_face_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[string_view_36]] - `references` [EXTRACTED]
- [[uint32_t_99]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57