---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L242"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:242](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:242)

```cpp
Design design(int way, std::mt19937_64& rng) {
  Design d;
  Graph& g = d.g;
  const auto angle = [&rng] { return kTurnPi * any(rng); };
  const auto at = [&g](NodeId n, double x, double y, double z) {
    return g.add(Kind::Transform, {n}, {x, y, z});
  };
  // Round about its own z.
  const auto round = [&](Kind kind, std::vector<double> sizes, std::string_view name = {}) {
    if (way == 2 && kind == Kind::Cone) std::swap(sizes[0], sizes[1]);
    const NodeId n = leaf(g, kind, sizes, name);
    if (way == 0) return n;
    return placed(g, n, way == 1 ? about_z(angle()) : compose(half_turn(0), about_z(angle())));
  };
  const auto box = [&](double x, double y, double z, std::string_view name = {}) {
    if (way == 0) return leaf(g, Kind::Box, {x, y, z}, name);
    if (way == 1) {
      return placed(g, leaf(g, Kind::Box, {x, y, z}, name), half_turn(static_cast<int>(rng() % 3)));
    }
    // A quarter turn about z: its own x lies along y, and its own y along -x.
    return placed(g, leaf(g, Kind::Box, {y, x, z}, name),
                  Frame3{{0, 0, 0}, {0, 1, 0}, {-1, 0, 0}, {0, 0, 1}});
  };
  const auto ball = [&](double size, std::string_view name) {
    const NodeId n = leaf(g, Kind::Sphere, {size}, name);
    return way == 0 ? n : placed(g, n, any_place(rng, 0.0));
  };
  const auto plane = [&](Vec3 n, double offset, std::string_view name) {
    if (way == 0) return leaf(g, Kind::Plane, {n.x, n.y, n.z, offset}, name);
    if (way == 2) return leaf(g, Kind::Plane, {2 * n.x, 2 * n.y, 2 * n.z, 2 * offset}, name);
    const Vec3 a = fg::any_perpendicular(n);
    const Vec3 b = cross(n, a);
    return placed(g, leaf(g, Kind::Plane, {n.x, n.y, n.z, offset}, name),
                  about(n, angle(), (30.0 * any(rng)) * a + (30.0 * any(rng)) * b));
  };

  const double c = std::cos(0.4);
  const double s = std::sin(0.4);
  const NodeId block = box(40.0, 30.0, 12.0, "block");
  const NodeId leaning =
      g.add(Kind::Transform, {round(Kind::Cylinder, {7.0, 50.0}, "leaning hole")},
            {5.0, 3.0, 1.0, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
  const NodeId round_box = g.add(Kind::Offset, {box(8.0, 6.0, 10.0)}, {1.5});
  const NodeId round_rod = g.add(Kind::Offset, {round(Kind::Cylinder, {6.0, 9.0})}, {1.0});
  const NodeId cone = round(Kind::Cone, {9.0, 3.0, 8.0}, "cone");
  const NodeId ring = round(Kind::Torus, {12.0, 3.0}, "ring");
  const NodeId pill = g.add(Kind::Scale, {round(Kind::Capsule, {2.0, 5.0})}, {2.0}, "pill");
  const NodeId body = g.add(Kind::Union,
                            {block, at(round_box, -12, 4, 9), at(cone, 8, -6, 10),
                             at(ring, -4, -6, 6), at(round_rod, 14, 8, 8)},
                            {});
  const NodeId cut =
      g.add(Kind::Difference, {body, leaning, at(ball(9.0, "ball"), 17, -12, 6)}, {});
  const NodeId below = plane({0.0, 0.6, 0.8}, 16.0, "slanted cut");
  const NodeId not_pill = g.add(Kind::Complement, {at(pill, -15, -10, 3)}, {});
  d.root = g.add(Kind::Intersection, {cut, below, not_pill}, {}, "everything");
  return d;
}
```
<!-- context:end -->

## Connections
- [[Design_1]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[about()]] - `calls` [EXTRACTED]
- [[about_z()_1]] - `calls` [EXTRACTED]
- [[any_place()_3]] - `calls` [EXTRACTED]
- [[compose()]] - `calls` [INFERRED]
- [[half_turn()]] - `calls` [EXTRACTED]
- [[leaf()]] - `calls` [EXTRACTED]
- [[mt19937_64_8]] - `references` [EXTRACTED]
- [[placed()_4]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279