---
source_file: "src/core/json.cpp"
type: "code"
community: "Community 19"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_19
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
- [[dot-routes()]] - `calls` [INFERRED]
- [[append_string()]] - `calls` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]
- [[string_32]] - `references` [EXTRACTED]
- [[string_view_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_19