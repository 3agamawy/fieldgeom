---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 375"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_375
---

# primitives()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:115)

```cpp
const std::vector<Primitive>& primitives() {
  static const std::vector<Primitive> all = {
      {"plane", Kind::Plane, {0.0, 0.6, 0.8, 16.0}, 40.0, Onto::Along},
      {"sphere", Kind::Sphere, {18.0}, 20.0, Onto::AnyTurn},
      {"box", Kind::Box, {40.0, 30.0, 12.0}, 40.0, Onto::HalfTurn},
      {"cylinder", Kind::Cylinder, {14.0, 50.0}, 40.0, Onto::AboutZ},
      {"capsule", Kind::Capsule, {8.0, 20.0}, 25.0, Onto::AboutZ},
      {"cone", Kind::Cone, {18.0, 6.0, 16.0}, 25.0, Onto::AboutZ},
      {"torus", Kind::Torus, {24.0, 6.0}, 30.0, Onto::AboutZ}};
  return all;
}
```
<!-- context:end -->

## Connections
- [[Primitive]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[vector_118]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_375