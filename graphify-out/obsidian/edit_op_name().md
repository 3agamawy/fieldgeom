---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# edit_op_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:171)

```cpp
std::string_view edit_op_name(EditOp op) {
  switch (op) {
    case EditOp::Resize:
      return "resize";
    case EditOp::Move:
      return "move";
    case EditOp::Remove:
      return "remove";
  }
  return "remove";
}
```
<!-- context:end -->

## Connections
- [[EditOp]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[plan_edit()]] - `calls` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172