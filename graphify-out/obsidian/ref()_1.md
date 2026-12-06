---
source_file: "src/brep/check.cpp"
type: "code"
community: "Expected Shell Data"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:21)

```cpp
std::string ref(const SourceRef& s) {
  return s.entity_id == 0 ? std::string("(no id)") : "#" + std::to_string(s.entity_id);
}
```
<!-- context:end -->

## Connections
- [[SourceRef]] - `references` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[check.cpp]] - `contains` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[string_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data