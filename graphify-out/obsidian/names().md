---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# names()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:148](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:148)

```cpp
std::string names(const std::vector<const fg::io::Occurrence*>& path) {
  std::string out;
  for (const fg::io::Occurrence* o : path) out += (out.empty() ? "" : "/") + o->name;
  return out;
}
```
<!-- context:end -->

## Connections
- [[Occurrence]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[string_53]] - `references` [EXTRACTED]
- [[vector_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data