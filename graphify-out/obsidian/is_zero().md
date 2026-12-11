---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 287"
location: "L158"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# is_zero()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:158](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:158)

```cpp
bool is_zero(const XV3& v) { return v.x == 0.0 && v.y == 0.0 && v.z == 0.0; }
```
<!-- context:end -->

## Connections
- [[XV3]] - `references` [EXTRACTED]
- [[expect_geometry()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287