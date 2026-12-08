---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L473"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:473](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:473)

```cpp
  void face(const PFace& f) {
    const SurfaceGeom& g = f.g;
    brick::FaceT<double> o{};
    o.name = f.model_face;
    o.sense = d_.flip * f.sense;
    o.lo = flat(f.box.lo - mid_);
    o.hi = flat(f.box.hi - mid_);
    o.z = flat(g.frame.z);
    o.r = g.r;
    o.big = g.big;
    // Along a plane or an axis the origin may lie anywhere. The nearest place keeps numbers small.
    Vec3 at = g.frame.origin - mid_;
    const double up = dot(at, g.frame.z);
    switch (g.kind) {
      case SurfaceKind::Plane:
        o.kind = brick::kPlane;
        at = up * g.frame.z;
        break;
      case SurfaceKind::Cylinder:
        o.kind = brick::kCylinder;
        at = at - up * g.frame.z;
        break;
      case SurfaceKind::Sphere:
        o.kind = brick::kSphere;
        break;
      case SurfaceKind::Cone:
        o.kind = brick::kCone;
        o.c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
        o.s1 = g.k * o.c1;
        o.tip = g.r / g.k * o.c1;
        break;
      default:
        o.kind = brick::kTorus;
        break;
    }
    o.o = flat(at);
    const std::vector<Corner> corners = corners_of(d_, f);
    const auto first = static_cast<std::uint32_t>(t_.uses.size());
    Points points;
    for (std::uint32_t i = 0; i < f.trim.size(); ++i) {
      const bool along = f.trim[i].along;
      const std::uint32_t index = f.trim[i].edge;
      const PEdge& e = d_.edges[index];
      if (plain(e)) {
        use(first_[index],
            normal_of(e.st, [&](const Vec3& x) { return left_of(f, along, x, grows_at(e.st, x)); }),
            0);
      }
      // What the nearest point x' of a link says is what a point x of the edge says that lies
      // within `off` of x' on the same part of the edge: the two ways into the face are within
      // kTurn of each other, and the two points within `off`, which tauA holds. And x is at most
      // 2 off farther from the foot than the nearest point of the whole boundary, so both tell the
      // same side unless two pieces of the boundary pass that close to each other, and then the
      // votes disagree and the point is redone.
      for (std::uint32_t k = 0; k < chains_[index].size(); ++k) {
        const Link& l = chains_[index][k];
        Vec3 n;
        if (l.arc.off < kInf) {
          n = left_of(f, along, l.middle, l.way);
          if (l.arc.radius > 0.0) {
            n = {dot(n, unit(l.middle - l.arc.centre)), dot(n, l.arc.axis), 0.0};
          }
        }
        use(first_[index] + k, n, 0);
      }
      for (const int end : {0, 1}) {
        if (has_ends(e)) {
          points.add(end == 0 ? e.v0 : e.v1, end_point(e, end), corners[i].left[end], 0,
                     plain(e) ? first_[index] << 1 | static_cast<std::uint32_t>(end) : kNoIndex);
        }
      }
    }
    for (const Point& p : points.all) {
      point(p);
    }
    o.first = first;
    o.count = static_cast<std::uint32_t>(t_.uses.size()) - first;
    t_.faces.push_back(o);
    if (g.kind == SurfaceKind::Cone) {
      tip(f, o.sense);
```
*… 2 more lines: [src/brep/bricks_build.cpp:473-554](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:473)*
<!-- context:end -->

## Connections
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-end_point()]] - `calls` [EXTRACTED]
- [[dot-has_ends()]] - `calls` [EXTRACTED]
- [[dot-normal_of()]] - `calls` [EXTRACTED]
- [[dot-point()]] - `calls` [INFERRED]
- [[dot-tip()]] - `calls` [EXTRACTED]
- [[dot-use()_1]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]
- [[dot()_4]] - `calls` [INFERRED]
- [[flat()]] - `calls` [EXTRACTED]
- [[grows_at()]] - `calls` [EXTRACTED]
- [[left_of()]] - `calls` [EXTRACTED]
- [[plain()]] - `calls` [EXTRACTED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157