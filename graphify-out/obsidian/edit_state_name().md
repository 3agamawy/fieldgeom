---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# edit_state_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:183](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:183)

```cpp
std::string_view edit_state_name(EditState s) {
  switch (s) {
    case EditState::Ok:
      return "ok";
    case EditState::Changed:
      return "changed";
    case EditState::Ambiguous:
      return "ambiguous";
    case EditState::Broken:
      return "broken";
  }
  return "broken";
}
```
<!-- context:end -->

## Connections
- [[EditState]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]
- [[write_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172