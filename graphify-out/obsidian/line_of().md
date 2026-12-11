---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 307"
location: "L371"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# line_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:371](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:371)

```cpp
std::uint64_t line_of(const brep::Model& m, std::uint32_t face) {
  return face < m.faces.size() ? m.faces[face].source.entity_id : 0;
}
```
<!-- context:end -->

## Connections
- [[Model_26]] - `references` [EXTRACTED]
- [[compare()_1]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_60]] - `references` [EXTRACTED]
- [[uint64_t_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307