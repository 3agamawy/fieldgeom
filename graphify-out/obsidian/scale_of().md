---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Checks"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Checks
---

# scale_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:137](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:137)

```cpp
double scale_of(const XV3& v) { return std::max({std::fabs(v.x), std::fabs(v.y), std::fabs(v.z)}); }
```
<!-- context:end -->

## Connections
- [[XV3]] - `references` [EXTRACTED]
- [[expect_vec()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Checks