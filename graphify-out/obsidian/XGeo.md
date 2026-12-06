---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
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
- [[id_9]] - `defines` [EXTRACTED]
- [[kind_11]] - `defines` [EXTRACTED]
- [[o_1]] - `defines` [EXTRACTED]
- [[params_4]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_23]] - `references` [EXTRACTED]
- [[x_2]] - `defines` [EXTRACTED]
- [[y_2]] - `defines` [EXTRACTED]
- [[z_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data