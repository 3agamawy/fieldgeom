---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 114"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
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
- [[map]] - `references` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]
- [[uint64_t_4]] - `references` [EXTRACTED]
- [[vector_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114