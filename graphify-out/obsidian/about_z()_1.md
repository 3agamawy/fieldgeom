---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# about_z()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:70)

```cpp
// A turn about z, through the origin.
Frame3 about_z(double angle) {
  const double c = std::cos(angle);
  const double s = std::sin(angle);
  return {{0, 0, 0}, {c, s, 0}, {-s, c, 0}, {0, 0, 1}};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[onto_itself()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279