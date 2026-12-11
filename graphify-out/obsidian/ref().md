---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:25)

```cpp
std::string ref(const SourceRef& s) {
  return s.entity_id == 0 ? std::string("(no id)") : "#" + std::to_string(s.entity_id);
}
```
<!-- context:end -->

## Connections
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[join_vertices()]] - `calls` [EXTRACTED]
- [[string_7]] - `references` [EXTRACTED]
- [[turn_loops()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117