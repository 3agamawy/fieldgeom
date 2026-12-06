---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# XLoop

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:56)

```cpp
struct XLoop {
  std::uint64_t vertex;
  std::vector<XCoEdge> coedges;
};
```
<!-- context:end -->

## Connections
- [[XCoEdge]] - `references` [EXTRACTED]
- [[XFace]] - `references` [EXTRACTED]
- [[coedges_1]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same_cycle()]] - `references` [EXTRACTED]
- [[uint64_t_23]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]
- [[vertex_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops