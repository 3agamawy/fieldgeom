---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Community 225"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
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
- [[TEST()_35]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]
- [[vector_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225