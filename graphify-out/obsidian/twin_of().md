---
source_file: "tests/brep_support.h"
type: "code"
community: "Diagnostics Counts"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# twin_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:87)

```cpp
// The twin of a test file, with the sizes of tools/gen_step_fixtures.py. root.v == 0: none.
inline Twin twin_of(const std::string& file) {
  Twin t;
  Graph& g = t.g;
  const Vec3 X{1, 0, 0};
  const Vec3 Y{0, 1, 0};
  const Vec3 Z{0, 0, 1};
  if (file == "box.stp") {
    t.root = box_between(g, {0, 0, 0}, {40.0, 30.5, 12.7});
  } else if (file == "cylinder_seam.stp" || file == "cylinder_seamless.stp") {
    t.root = cylinder_at(g, {5.0, -3.0, 2.0}, Z, 7.5, 0.0, 22.0);
  } else if (file == "sphere_seam.stp" || file == "sphere_vertex_loop.stp") {
    t.root = moved(g, g.add(Kind::Sphere, {}, {25.0}), {1.0, 2.0, 3.0});
  } else if (file == "torus.stp") {
    t.root = moved(g, g.add(Kind::Torus, {}, {40.0, 12.0}), {0.0, 0.0, 5.0});
  } else if (file == "cone_frustum.stp") {
    t.root = moved(g, g.add(Kind::Cone, {}, {12.0, 22.0, 15.0}), {0.0, 0.0, 7.5});
  } else if (file == "cone_apex.stp" || file == "cone_bare_apex.stp") {
    t.root = moved(g, g.add(Kind::Cone, {}, {18.0, 0.0, 14.0}), {2.0, 3.0, 7.0});
  } else if (file == "cylinder_cut.stp") {
    const double phi = 25.0 * kPi / 180.0;
    t.root = g.add(Kind::Intersection,
                   {cylinder_at(g, {0, 0, 0}, Z, 8.0, 0.0, 200.0),
                    half_space(g, {0, 0, 20.0}, {std::sin(phi), 0.0, std::cos(phi)})},
                   {});
  } else if (file == "cylinder_rounded.stp") {
    t.root = g.add(Kind::Union,
                   {cylinder_at(g, {0, 0, 0}, Z, 10.0, 0.0, 13.0),
                    cylinder_at(g, {0, 0, 0}, Z, 7.0, 0.0, 16.0),
                    moved(g, g.add(Kind::Torus, {}, {14.0, 6.0}), {0.0, 0.0, 13.0})},
                   {});
  } else if (file == "bracket.stp") {
    const double th = 4.0;
    const double rf = 3.0;
    const double w = 24.0;
    const double l1 = 40.0;
    const double l2 = 32.0;
    const double c = th + rf;
    const double big = 1000.0;
    const Vec3 bend{c, 0.0, c};
    const NodeId corner =
        g.add(Kind::Difference,
              {box_between(g, {0, 0, 0}, {c, w, c}), cylinder_at(g, bend, Y, rf, -big, big)}, {});
    const NodeId legs = g.add(
        Kind::Union,
        {box_between(g, {0, 0, 0}, {l1, w, th}), box_between(g, {0, 0, 0}, {th, w, l2}), corner},
        {});
    const NodeId round = g.add(Kind::Union,
                               {half_space(g, {c, 0, 0}, -X), half_space(g, {0, 0, c}, -Z),
                                cylinder_at(g, bend, Y, c, -big, big)},
                               {});
    const NodeId profile = g.add(Kind::Intersection, {legs, round}, {});
    t.root = g.add(Kind::Difference,
                   {profile, cylinder_at(g, {26.0, 12.0, 0.0}, Z, 4.0, -big, big),
                    cylinder_at(g, {0.0, 12.0, 21.0}, X, 3.5, -big, big)},
                   {});
  } else if (file == "box_void.stp") {
    t.root = g.add(Kind::Difference,
                   {box_between(g, {0, 0, 0}, {30.0, 30.0, 30.0}),
                    moved(g, g.add(Kind::Sphere, {}, {16.0}), {15.0, 15.0, 15.0})},
                   {});
  } else if (file == "wedge.stp") {
    // What is left of a slab's corner region beside a cylinder lying on the slab: see
    // tools/gen_step_fixtures.py, wedge_solid.
    t.root = g.add(Kind::Difference,
                   {box_between(g, {0, 0, 0}, {8.0, 20.0, 10.0}),
                    cylinder_at(g, {0.0, 0.0, 10.0}, Y, 10.0, -1000.0, 1000.0)},
                   {});
  } else if (file == "sphere_cap.stp") {
    t.root = g.add(Kind::Intersection,
                   {moved(g, g.add(Kind::Sphere, {}, {20.0}), {3.0, -2.0, 1.0}),
                    half_space(g, {3.0, -2.0, 7.0}, -Z)},
                   {});
  } else if (file == "cylinder_cross_hole.stp") {
    t.root = g.add(Kind::Difference,
                   {cylinder_at(g, {0, 0, 0}, Z, 8.0, -10.0, 10.0),
                    cylinder_at(g, {0, 0, 0}, X, 3.0, -1000.0, 1000.0)},
                   {});
  } else if (file == "cone_two_cuts.stp") {
    // A cone cut by a plane along its axis (a hyperbola) and by a plane along one of its
```
*… 24 more lines: [tests/brep_support.h:86-189](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:86)*
<!-- context:end -->

## Connections
- [[TEST()_52]] - `calls` [INFERRED]
- [[TEST()_32]] - `calls` [INFERRED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[Twin]] - `references` [EXTRACTED]
- [[both()_1]] - `calls` [INFERRED]
- [[box_between()]] - `calls` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[cylinder_at()]] - `calls` [EXTRACTED]
- [[half_space()]] - `calls` [EXTRACTED]
- [[load()_2]] - `calls` [INFERRED]
- [[loaded()_3]] - `calls` [INFERRED]
- [[make_case()]] - `calls` [INFERRED]
- [[moved()_2]] - `calls` [EXTRACTED]
- [[string_112]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts