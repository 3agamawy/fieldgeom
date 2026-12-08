---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 319"
location: "L618"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_319
---

# Body

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:618](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:618)

```cpp
// What a solid is compared with when its surface passes through itself: how many times the surface
// goes around a point, and the boundary of the body as very many points. The body is where the
// surface goes around at least once.
struct Body {
  std::function<int(Vec3)> around;
  std::vector<Vec3> boundary;
  double cover = 0.0;       // every place of the boundary has one of the points within this
  std::vector<Vec3> inner;  // places of the surface that lie inside the body
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[around_1]] - `defines` [EXTRACTED]
- [[boundary_2]] - `defines` [EXTRACTED]
- [[cover_2]] - `defines` [EXTRACTED]
- [[expect_body()]] - `references` [EXTRACTED]
- [[function_7]] - `references` [EXTRACTED]
- [[inner]] - `defines` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[vector_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_319