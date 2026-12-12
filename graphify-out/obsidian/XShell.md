---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 134"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_134
---

# XShell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:65)

```cpp
struct XShell {
  std::uint64_t id;
  bool is_void, closed;
  int genus;
  std::uint32_t v, e, f, l, open_loops, boundary, nonmanifold, misoriented;
  std::vector<std::uint64_t> faces;
};
```
<!-- context:end -->

## Connections
- [[XSolid]] - `references` [EXTRACTED]
- [[boundary]] - `defines` [EXTRACTED]
- [[closed_1]] - `defines` [EXTRACTED]
- [[e]] - `defines` [EXTRACTED]
- [[f]] - `defines` [EXTRACTED]
- [[faces_4]] - `defines` [EXTRACTED]
- [[genus]] - `defines` [EXTRACTED]
- [[id_5]] - `defines` [EXTRACTED]
- [[is_void_1]] - `defines` [EXTRACTED]
- [[l]] - `defines` [EXTRACTED]
- [[misoriented]] - `defines` [EXTRACTED]
- [[nonmanifold]] - `defines` [EXTRACTED]
- [[open_loops]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_63]] - `references` [EXTRACTED]
- [[uint64_t_7]] - `references` [EXTRACTED]
- [[v_2]] - `defines` [EXTRACTED]
- [[vector_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_134