---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# XOcc

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:90)

```cpp
struct XOcc {
  const char* path;
  const char* part;
  std::array<double, 12> frame;  // origin, x, y, z
};
```
<!-- context:end -->

## Connections
- [[XFile]] - `references` [EXTRACTED]
- [[array_3]] - `references` [EXTRACTED]
- [[frame_6]] - `defines` [EXTRACTED]
- [[part_8]] - `defines` [EXTRACTED]
- [[path_9]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data