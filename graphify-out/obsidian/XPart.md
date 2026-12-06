---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Edge Data"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# XPart

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:81)

```cpp
struct XPart {
  const char* name;
  double length, angle, stated, measured;
  std::vector<XVertex> vertices;
  std::vector<XGeo> curves, surfaces;
  std::vector<XEdge> edges;
  std::vector<XFace> faces;
  std::vector<XSolid> solids;
};
```
<!-- context:end -->

## Connections
- [[XEdge]] - `references` [EXTRACTED]
- [[XFace]] - `references` [EXTRACTED]
- [[XFile]] - `references` [EXTRACTED]
- [[XGeo]] - `references` [EXTRACTED]
- [[XSolid]] - `references` [EXTRACTED]
- [[XVertex]] - `references` [EXTRACTED]
- [[angle]] - `defines` [EXTRACTED]
- [[curves]] - `defines` [EXTRACTED]
- [[edges]] - `defines` [EXTRACTED]
- [[expect_part()]] - `references` [EXTRACTED]
- [[faces]] - `defines` [EXTRACTED]
- [[length]] - `defines` [EXTRACTED]
- [[measured]] - `defines` [EXTRACTED]
- [[name]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[solids]] - `defines` [EXTRACTED]
- [[stated]] - `defines` [EXTRACTED]
- [[surfaces]] - `defines` [EXTRACTED]
- [[vector_55]] - `references` [EXTRACTED]
- [[vertices]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data