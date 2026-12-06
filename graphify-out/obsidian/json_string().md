---
source_file: "src/core/json.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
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
- [[string_27]] - `references` [EXTRACTED]
- [[string_view_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders