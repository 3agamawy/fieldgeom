---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Core Unit Tests"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Unit_Tests
---

# magnitude()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:88)

```cpp
// The band abs(d) lies in when d lies in v.
Interval magnitude(const Interval& v) { return fg::abs(v); }
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[expect_honest()]] - `calls` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Unit_Tests