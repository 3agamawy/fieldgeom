---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Checks"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Checks
---

# by_entity()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:149](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:149)

```cpp
template <class T>
std::map<std::uint64_t, std::uint32_t> by_entity(const std::vector<T>& items) {
  std::map<std::uint64_t, std::uint32_t> m;
  for (std::uint32_t i = 0; i < items.size(); ++i) m[items[i].source.entity_id] = i;
  return m;
}
```
<!-- context:end -->

## Connections
- [[expect_geometry()]] - `calls` [EXTRACTED]
- [[expect_part()]] - `calls` [EXTRACTED]
- [[map_1]] - `references` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_32]] - `references` [EXTRACTED]
- [[uint64_t_27]] - `references` [EXTRACTED]
- [[vector_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Checks