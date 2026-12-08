---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# faces_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:171)

```cpp
std::uint32_t faces_of(const fg::brep::Model& m) {
  std::uint32_t faces = 0;
  for (const fg::brep::Shell& shell : m.solids[0].shells) {
    faces += static_cast<std::uint32_t>(shell.faces.size());
  }
  return faces;
}
```
<!-- context:end -->

## Connections
- [[Model_13]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34