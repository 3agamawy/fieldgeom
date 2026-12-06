---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# cases()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:35)

```cpp
inline std::vector<Case> cases() {
  return {
      {Shape::Plane, {0, 0, 1, 0}, 5}, {Shape::Plane, {1, 2, -2, 6}, 5},
      {Shape::Sphere, {2.5}, 2.5},     {Shape::Box, {2, 3, 0.5}, 3},
      {Shape::Cylinder, {1.5, 4}, 4},  {Shape::Cylinder, {10, 0.25}, 10},
      {Shape::Capsule, {1, 3}, 4},     {Shape::Capsule, {2, 0}, 2},
      {Shape::Cone, {3, 1, 2}, 3},     {Shape::Cone, {2, 0, 3}, 3},
      {Shape::Cone, {0, 2.5, 1}, 2.5}, {Shape::Cone, {1.5, 1.5, 2}, 2},
      {Shape::Torus, {5, 1.5}, 6.5},
  };
}
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity