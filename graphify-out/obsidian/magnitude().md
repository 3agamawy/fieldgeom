---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 115"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_115
---

# magnitude()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:90)

```cpp
// The band abs(d) lies in when d lies in v.
Interval magnitude(const Interval& v) { return fg::abs(v); }
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_32]] - `calls` [EXTRACTED]
- [[expect_honest()]] - `calls` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_115