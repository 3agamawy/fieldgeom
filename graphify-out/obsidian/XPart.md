---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Part Data"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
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
- [[curves_1]] - `defines` [EXTRACTED]
- [[edges_6]] - `defines` [EXTRACTED]
- [[expect_part()]] - `references` [EXTRACTED]
- [[faces_7]] - `defines` [EXTRACTED]
- [[length]] - `defines` [EXTRACTED]
- [[measured]] - `defines` [EXTRACTED]
- [[name_18]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[solids_6]] - `defines` [EXTRACTED]
- [[stated_2]] - `defines` [EXTRACTED]
- [[surfaces_1]] - `defines` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]
- [[vertices_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data