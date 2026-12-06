---
source_file: "src/brep/check.cpp"
type: "code"
community: "Web Stack Licences"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:21)

```cpp
std::string ref(const SourceRef& s) {
  return s.entity_id == 0 ? std::string("(no id)") : "#" + std::to_string(s.entity_id);
}
```
<!-- context:end -->

## Connections
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()_2]] - `calls` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[string_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences