---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 293"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# half_turn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:76)

```cpp
// A half turn about x (0), y (1) or z (2): exact, every number is 0, 1 or -1.
Frame3 half_turn(int axis) {
  const double x = axis == 0 ? 1.0 : -1.0;
  const double y = axis == 1 ? 1.0 : -1.0;
  const double z = axis == 2 ? 1.0 : -1.0;
  return {{0, 0, 0}, {x, 0, 0}, {0, y, 0}, {0, 0, z}};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[onto_itself()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293