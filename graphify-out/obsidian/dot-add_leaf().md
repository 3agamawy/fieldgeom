---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 22"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# .add_leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements::add_leaf` · in [[elements.h]] · [src/mesh/elements.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:68)

```cpp
  void add_leaf(const compile::Leaf& leaf, std::uint32_t index, double level, bool flipped);
```

Defined at [src/mesh/elements.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.cpp:58):

```cpp
void Elements::add_leaf(const compile::Leaf& leaf, std::uint32_t index, double level,
                        bool flipped) {
  Place place;
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) place.m[i][j] = leaf.place.to_local.m[i][j].mid();
  }
  place.c = leaf.place.to_local.c.mid();
  place.stretch = leaf.place.stretch.mid();
  place.level = level / place.stretch;
  place.leaf = index;
  const double grow = place.level;
  place.rounded = grow > 0.0;

  Element base;
  base.flipped = flipped;
  base.place = static_cast<std::uint32_t>(places_.size());
  const prim::Params& k = leaf.params;
  const auto add = [&](Element::Kind kind, std::initializer_list<double> v) -> Element& {
    Element e = base;
    e.kind = kind;
    std::copy(v.begin(), v.end(), e.v);
    list_.push_back(e);
    return list_.back();
  };
  const auto segment = [&](double r0, double z0, double r1, double z1, double nr, double nz) {
    add(Element::Kind::Segment,
        {r0 + grow * nr, z0 + grow * nz, r1 + grow * nr, z1 + grow * nz, nr, nz});
  };
  const auto arc = [&](double r, double z, double radius, int out, int up) {
    if (!(radius > 0.0)) return;
    Element& e = add(Element::Kind::Arc, {r, z, radius});
    e.side[0] = static_cast<signed char>(out);
    e.side[1] = static_cast<signed char>(up);
  };
  switch (leaf.kind) {
    case compile::LeafKind::Plane: {
      const double l = std::sqrt(k[0] * k[0] + k[1] * k[1] + k[2] * k[2]);
      add(Element::Kind::Plane, {k[0] / l, k[1] / l, k[2] / l, k[3] / l + grow});
      break;
    }
    case compile::LeafKind::Sphere:
      arc(0.0, 0.0, k[0] + grow, 0, 0);
      break;
    case compile::LeafKind::Torus:
      arc(k[0], 0.0, k[1] + grow, 0, 0);
      break;
    case compile::LeafKind::Capsule:
      add(Element::Kind::Segment, {k[0] + grow, -k[1], k[0] + grow, k[1], 1.0, 0.0});
      arc(0.0, -k[1], k[0] + grow, 0, -1);
      arc(0.0, k[1], k[0] + grow, 0, 1);
      places_.push_back(place);
      places_.back().rounded = true;  // the wall runs into the two halves of a sphere
      return;
    case compile::LeafKind::Cylinder:
    case compile::LeafKind::Cone: {
      const bool cone = leaf.kind == compile::LeafKind::Cone;
      const double r1 = k[0];
      const double r2 = cone ? k[1] : k[0];
      const double h = cone ? k[2] : k[1];
      const double l = hypot2(2.0 * h, r2 - r1);
      segment(r1, -h, r2, h, 2.0 * h / l, (r1 - r2) / l);
      if (r1 > 0.0) segment(0.0, -h, r1, -h, 0.0, -1.0);
      if (r2 > 0.0) segment(0.0, h, r2, h, 0.0, 1.0);
      if (grow > 0.0) {
        arc(r1, -h, grow, cone ? 0 : 1, cone ? 0 : -1);
        arc(r2, h, grow, cone ? 0 : 1, cone ? 0 : 1);
      }
      break;
    }
    case compile::LeafKind::Box:
      for (int s = 0; s < 27; ++s) {
        const int side[3] = {s % 3 - 1, s / 3 % 3 - 1, s / 9 - 1};
        const int axes = std::abs(side[0]) + std::abs(side[1]) + std::abs(side[2]);
        if (axes == 0 || (axes > 1 && !(grow > 0.0))) continue;
        Element& e = add(Element::Kind::BoxPart, {k[0], k[1], k[2]});
        for (int a = 0; a < 3; ++a) e.side[a] = static_cast<signed char>(side[a]);
      }
      break;
    case compile::LeafKind::Revolve:
    case compile::LeafKind::FaceSet:
```
<!-- context:end -->

## Connections
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Elements]] - `method` [EXTRACTED]
- [[ElementsElements()]] - `calls` [INFERRED]
- [[Leaf_7]] - `references` [EXTRACTED]
- [[elements.cpp]] - `contains` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[uint32_t_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_22