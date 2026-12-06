---
source_file: "src/compile/compile.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# Size

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:43)

```cpp
// The names of a primitive's numbers as the graph gives them, and whether 0 is allowed.
struct Size {
  std::string_view name;
  bool zero_ok = false;
};
```
<!-- context:end -->

## Connections
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[name_11]] - `defines` [EXTRACTED]
- [[sizes_of()]] - `references` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]
- [[zero_ok]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types