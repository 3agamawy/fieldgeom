---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Core Unit Tests"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Unit_Tests
---

# half_width()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:86)

```cpp
double half_width(const Interval& v) { return 0.5 * (v.hi() - v.lo()); }
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Unit_Tests