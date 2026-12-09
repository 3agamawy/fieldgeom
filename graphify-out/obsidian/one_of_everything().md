---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Community 299"
location: "L177"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# one_of_everything()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:177](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:177)

```cpp
// One node of every kind that is accepted, with numbers and names that are easy to get wrong.
Shape one_of_everything() {
  Shape s;
  fg::graph::Graph& g = s.graph;
  const fg::graph::ParamId r = g.add_param("ball \"\xC3\x98\" <mm>", 0.1 + 0.2);
  const fg::graph::ParamId unused = g.add_param("", 1e-300);
  (void)unused;
  const NodeId ball = g.add(Kind::Sphere, {}, {Scalar(r)}, "ball");
  const NodeId box = g.add(Kind::Box, {}, {4.0, 5.5, 123456789.12345679});
  const NodeId rod = g.add(Kind::Cylinder, {}, {2.0, 9.0});
  const NodeId pill = g.add(Kind::Capsule, {}, {1.5, 4.0});
  const NodeId tip = g.add(Kind::Cone, {}, {3.0, 0.0, 2.0});
  const NodeId ring = g.add(Kind::Torus, {}, {6.0, 1.0});
  const NodeId floor = g.add(Kind::Plane, {}, {0.0, 0.0, 1.0, -0.25});
  const NodeId moved = g.add(Kind::Transform, {rod}, {-0.0, 2.0, 3.0});
  const NodeId turned =
      g.add(Kind::Transform, {pill}, {1.0, 2.0, 3.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0});
  const NodeId scaled = g.add(Kind::Scale, {tip}, {2.5});
  const NodeId grown = g.add(Kind::Offset, {ball}, {0.5});
  const NodeId both = g.add(Kind::Union, {box, moved, turned, scaled, ring}, {});
  const NodeId cut = g.add(Kind::Intersection, {both, floor}, {});
  const NodeId outside = g.add(Kind::Complement, {grown}, {});
  s.root = g.add(Kind::Intersection, {cut, outside}, {}, "everything");
  // A suppressed input of a Boolean is left out, and says so in the file.
  fg::graph::Node off = *g.find(ring);
  off.suppressed = true;
  g = g.with_node(off);
  return s;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[Scalar]] - `calls` [INFERRED]
- [[Shape_24]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[What it does not do_2]] - `references` [INFERRED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299