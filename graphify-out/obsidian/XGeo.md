---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 139"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_139
---

# XGeo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:41)

```cpp
struct XGeo {
  std::uint64_t id;
  const char* kind;
  XV3 o, x, y, z;
  std::array<double, 2> params;
};
```
<!-- context:end -->

## Connections
- [[XPart]] - `references` [EXTRACTED]
- [[XV3]] - `references` [EXTRACTED]
- [[array_3]] - `references` [EXTRACTED]
- [[expect_geometry()]] - `references` [EXTRACTED]
- [[id_5]] - `defines` [EXTRACTED]
- [[kind_10]] - `defines` [EXTRACTED]
- [[o_3]] - `defines` [EXTRACTED]
- [[params]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[x_8]] - `defines` [EXTRACTED]
- [[y_7]] - `defines` [EXTRACTED]
- [[z_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_139