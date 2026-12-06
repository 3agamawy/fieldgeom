---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# json_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json.cpp]] · [src/core/json.cpp:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:78)

```cpp
std::string json_string(std::string_view value) {
  std::string out;
  append_string(out, value);
  return out;
}
```
<!-- context:end -->

## Connections
- [[append_string()_1]] - `calls` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]
- [[string_24]] - `references` [EXTRACTED]
- [[string_view_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping