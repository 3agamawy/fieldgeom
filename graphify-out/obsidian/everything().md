---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 254"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_254
---

# everything()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:53)

```cpp
// One of every kind that has a formula, turned, scaled, grown and cut. No symmetry.
Part everything() {
  Part p;
  Graph& g = p.graph;
  const double c = std::cos(0.4);
  const double s = std::sin(0.4);
  const auto at = [&g](NodeId n, double x, double y, double z) {
    return g.add(Kind::Transform, {n}, {x, y, z});
  };
  const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
  const NodeId leaning =
      g.add(Kind::Transform, {g.add(Kind::Cylinder, {}, {7.0, 50.0}, "leaning hole")},
            {5.0, 3.0, 1.0, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
  const NodeId round_box = g.add(Kind::Offset, {g.add(Kind::Box, {}, {8.0, 6.0, 10.0})}, {1.5});
  const NodeId round_rod = g.add(Kind::Offset, {g.add(Kind::Cylinder, {}, {6.0, 9.0})}, {1.0});
  const NodeId cone = g.add(Kind::Cone, {}, {9.0, 3.0, 8.0}, "cone");
  const NodeId ring = g.add(Kind::Torus, {}, {12.0, 3.0}, "ring");
  const NodeId pill = g.add(Kind::Scale, {g.add(Kind::Capsule, {}, {2.0, 5.0})}, {2.0}, "pill");
  const NodeId ball = g.add(Kind::Sphere, {}, {9.0}, "ball\nwith # in its name");
  const NodeId body = g.add(Kind::Union,
                            {block, at(round_box, -12, 4, 9), at(cone, 8, -6, 10),
                             at(ring, -4, -6, 6), at(round_rod, 14, 8, 8)},
                            {});
  const NodeId cut = g.add(Kind::Difference, {body, leaning, at(ball, 17, -12, 6)}, {});
  const NodeId below = g.add(Kind::Plane, {}, {0.0, 0.6, 0.8, 16.0}, "slanted cut");
  const NodeId not_pill = g.add(Kind::Complement, {at(pill, -15, -10, 3)}, {});
  p.root = g.add(Kind::Intersection, {cut, below, not_pill}, {}, "everything");
  return p;
}
```
<!-- context:end -->

## Connections
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[parts()]] - `calls` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_254