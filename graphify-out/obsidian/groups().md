---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L506"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# groups()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:506](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:506)

```cpp
std::vector<Group> groups() {
  // box.stp goes from its own corner; the second one stands against a side of the first.
  const auto box = bricks_of("box.stp");
  const Vec3 size = box->set->info().bounds.hi - box->set->info().bounds.lo;
  const double big = norm(size);
  return {
      {"apart", {{"bracket.stp", {}, {}}, {"torus.stp", {3.0 * big, big, 0.0}, {0.3, 0.2, -0.5}}}},
      {"touching", {{"box.stp", {}, {}}, {"box.stp", {size.x, 0.0, 0.0}, {}}}},
      {"almost touching", {{"box.stp", {}, {}}, {"box.stp", {size.x + 1e-5, 0.0, 0.0}, {}}}},
      {"the same twice", {{"box.stp", {}, {}}, {"box.stp", {}, {}}}, 0.6},
      {"crossing", {{"box.stp", {}, {}}, {"box.stp", 0.4 * size, {0.4, -0.7, 0.2}}}},
      // wedge.stp is 8 x 20 x 4 mm and lies wholly in the material of the box, 4 mm from its
      // nearest side. Every point near it is inside the box and near another solid.
      {"one in another", {{"box.stp", {}, {}}, {"wedge.stp", {10.0, 5.0, 4.0}, {}}}, 0.5},
      {"many",
       {{"bracket.stp", {}, {}},
        {"cylinder_cut.stp", {0.3 * big, 0.0, 0.0}, {1.0, 0.0, 0.3}},
        {"box_void.stp", {0.0, 0.8 * big, 0.0}, {0.0, 0.4, 0.0}},
        {"sphere_seam.stp", {0.1 * big, 0.8 * big, 0.1 * big}, {}},
        {"box.stp", {-big, 0.0, 0.2 * big}, {0.0, 0.0, 0.8}},
        {"box.stp", {-big, -big, 0.2 * big}, {0.0, 0.3, 0.8}}}},
  };
}
```
<!-- context:end -->

## Connections
- [[Group_2]] - `references` [EXTRACTED]
- [[TEST()_44]] - `calls` [EXTRACTED]
- [[bricks_of()_1]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[vector_139]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48