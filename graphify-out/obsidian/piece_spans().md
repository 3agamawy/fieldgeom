---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# piece_spans()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:135](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:135)

```cpp
Set piece_spans(const Piece& p, const Ray& ray) {
  const double w[3] = {ray.origin.x, ray.origin.y, ray.origin.z};
  const double v[3] = {ray.way.x, ray.way.y, ray.way.z};
  double o[3];
  double d[3];
  for (int i = 0; i < 3; ++i) {
    o[i] = p.m[i][0] * w[0] + p.m[i][1] * w[1] + p.m[i][2] * w[2] + p.c[i];
    d[i] = p.m[i][0] * v[0] + p.m[i][1] * v[1] + p.m[i][2] * v[2];
  }
  const double dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
  const prim::Params& q = p.params;
  const auto ball = [&](double r, double dz) {
    const double z = o[2] - dz;
    return quadratic(dd, o[0] * d[0] + o[1] * d[1] + z * d[2],
                     o[0] * o[0] + o[1] * o[1] + z * z - r * r, dd);
  };
  const auto tube = [&](double r) {
    return quadratic(d[0] * d[0] + d[1] * d[1], o[0] * d[0] + o[1] * d[1],
                     o[0] * o[0] + o[1] * o[1] - r * r, dd);
  };
  switch (p.kind) {
    case compile::LeafKind::Plane: {
      // Inside where dot(n, p) <= dist.
      const double nd = q[0] * d[0] + q[1] * d[1] + q[2] * d[2];
      const double no = q[0] * o[0] + q[1] * o[1] + q[2] * o[2] - q[3];
      const double nn = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
      Set s;
      if (std::abs(nd) <= 1e-12 * nn * std::sqrt(dd)) {
        s = no <= 0.0 ? all() : Set{};
        s.sure = false;  // the ray runs along the plane
        return s;
      }
      nd > 0.0 ? s.add(-kInf, -no / nd) : s.add(-no / nd, kInf);
      return s;
    }
    case compile::LeafKind::Sphere:
      return ball(q[0], 0.0);
    case compile::LeafKind::Box:
      return intersect(intersect(slab(o[0], d[0], q[0]), slab(o[1], d[1], q[1])),
                       slab(o[2], d[2], q[2]));
    case compile::LeafKind::Cylinder:
      return intersect(tube(q[0]), slab(o[2], d[2], q[1]));
    case compile::LeafKind::Capsule:
      return unite(intersect(tube(q[0]), slab(o[2], d[2], q[1])),
                   unite(ball(q[0], -q[1]), ball(q[0], q[1])));
    case compile::LeafKind::Cone: {
      // Radius r1 at z = -h and r2 at z = +h: x^2 + y^2 <= (a z + b)^2 between the two ends.
      const double a = q[2] > 0.0 ? (q[1] - q[0]) / (2.0 * q[2]) : 0.0;
      const double b = 0.5 * (q[0] + q[1]);
      const double rz = a * o[2] + b;
      Set side = quadratic(d[0] * d[0] + d[1] * d[1] - a * a * d[2] * d[2],
                           o[0] * d[0] + o[1] * d[1] - a * d[2] * rz,
                           o[0] * o[0] + o[1] * o[1] - rz * rz, dd);
      return intersect(side, slab(o[2], d[2], q[2]));
    }
    default: {
      Set s;
      s.sure = false;
      return s;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Piece_9]] - `references` [EXTRACTED]
- [[Ray_2]] - `references` [EXTRACTED]
- [[Set]] - `references` [EXTRACTED]
- [[follow()_3]] - `calls` [EXTRACTED]
- [[intersect()]] - `calls` [EXTRACTED]
- [[quadratic()]] - `calls` [EXTRACTED]
- [[slab()]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]
- [[unite()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249