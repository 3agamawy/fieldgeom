---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# Size

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:46)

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
- [[name_30]] - `defines` [EXTRACTED]
- [[sizes_of()]] - `references` [EXTRACTED]
- [[string_view_20]] - `references` [EXTRACTED]
- [[zero_ok]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27