---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 196"
location: "L450"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:450](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:450)

```cpp
bool same(const Model& a, const Model& b) {
  for (std::size_t f = 0; f < a.faces.size(); ++f) {
    for (std::size_t l = 0; l < a.faces[f].loops.size(); ++l) {
      const std::vector<CoEdge>& x = a.faces[f].loops[l].coedges;
      const std::vector<CoEdge>& y = b.faces[f].loops[l].coedges;
      for (std::size_t i = 0; i < x.size(); ++i) {
        if (x[i].edge != y[i].edge || x[i].reversed != y[i].reversed) {
          return false;
        }
      }
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Model_10]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196