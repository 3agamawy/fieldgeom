---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 219"
location: "L634"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# random_design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:634](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:634)

```cpp
// Designs nobody would draw. Sizes and places are whole and half millimetres and most turns are
// quarter turns, so that faces often coincide, touch or meet in one corner.
NodeId random_design(std::mt19937_64& rng, Graph& g) {
  const auto upto = [&rng](int n) { return static_cast<int>(rng() % static_cast<unsigned>(n)); };
  const auto half = [&](int lo, int hi) { return 0.5 * (lo + upto(hi - lo + 1)); };
  NodeId shape;
  const int pieces = 2 + upto(5);
  for (int i = 0; i < pieces; ++i) {
    NodeId piece;
    switch (i == 0 ? upto(2) : upto(9)) {
      case 0:
      case 2:
      case 3:
        piece = g.add(Kind::Box, {}, {half(8, 40), half(8, 40), half(8, 40)});
        break;
      case 1:
      case 4:
      case 5:
        piece = g.add(Kind::Cylinder, {}, {half(4, 30), half(8, 50)});
        break;
      case 6:
        piece = g.add(Kind::Cone, {}, {half(0, 16), half(17, 30), half(8, 30)});
        break;
      case 7:
        piece = g.add(Kind::Sphere, {}, {half(6, 30)});
        break;
      default:
        piece = upto(2) == 0 ? g.add(Kind::Torus, {}, {half(20, 40), half(4, 14)})
                             : g.add(Kind::Capsule, {}, {half(4, 16), half(8, 30)});
        break;
    }
    if (i > 0) {
      const double x = half(-16, 16);
      const double y = upto(3) == 0 ? 0.0 : half(-16, 16);
      const double z = half(-16, 16);
      const int turn = upto(8);
      const double a = turn == 7 ? 0.1 * upto(30) : 0.0;
      const double c = std::cos(a);
      const double s = std::sin(a);
      if (turn < 4) {
        piece = g.add(Kind::Transform, {piece}, {x, y, z});
      } else if (turn == 4) {
        piece =
            g.add(Kind::Transform, {piece}, {x, y, z, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0});
      } else if (turn == 5) {
        piece =
            g.add(Kind::Transform, {piece}, {x, y, z, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0});
      } else {
        piece = g.add(Kind::Transform, {piece}, {x, y, z, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
      }
    }
    const int how = upto(5);
    shape = i == 0
                ? piece
                : g.add(how < 2 ? Kind::Union : (how < 4 ? Kind::Difference : Kind::Intersection),
                        {shape, piece}, {});
  }
  return shape;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219