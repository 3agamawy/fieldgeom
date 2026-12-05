---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Shell Data"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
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
- [[closed_2]] - `defines` [EXTRACTED]
- [[e]] - `defines` [EXTRACTED]
- [[f]] - `defines` [EXTRACTED]
- [[faces_6]] - `defines` [EXTRACTED]
- [[genus_1]] - `defines` [EXTRACTED]
- [[id_5]] - `defines` [EXTRACTED]
- [[is_void_1]] - `defines` [EXTRACTED]
- [[l]] - `defines` [EXTRACTED]
- [[misoriented]] - `defines` [EXTRACTED]
- [[nonmanifold]] - `defines` [EXTRACTED]
- [[open_loops_1]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]
- [[v]] - `defines` [EXTRACTED]
- [[vector_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data