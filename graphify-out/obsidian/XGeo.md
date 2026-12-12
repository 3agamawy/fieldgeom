---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 300"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_300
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
- [[array_12]] - `references` [EXTRACTED]
- [[expect_geometry()]] - `references` [EXTRACTED]
- [[id_12]] - `defines` [EXTRACTED]
- [[kind_27]] - `defines` [EXTRACTED]
- [[o_4]] - `defines` [EXTRACTED]
- [[params_4]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_7]] - `references` [EXTRACTED]
- [[x_19]] - `defines` [EXTRACTED]
- [[y_16]] - `defines` [EXTRACTED]
- [[z_20]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_300