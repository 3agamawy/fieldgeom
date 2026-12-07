---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 154"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# Corners

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:109](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:109)

```cpp
// The eight corners of a cell and how far each is from a few points of the solid.
struct Corners {
  Vec3 at[8];
  double upper[Anchors::kMost][8] = {};
  int anchors = 0;
  double pad = 0.0;

  // The box about c with the half sides a, b and d.
  void start(const Vec3& c, const Vec3& a, const Vec3& b, const Vec3& d) {
    for (int k = 0; k < 8; ++k) {
      at[k] = c + ((k & 1) != 0 ? a : -a) + ((k & 2) != 0 ? b : -b) + ((k & 4) != 0 ? d : -d);
    }
  }
  void start(const Vec3& c, double half) {
    start(c, {half, 0.0, 0.0}, {0.0, half, 0.0}, {0.0, 0.0, half});
  }
  void measure(const Anchors& from, double pad_) {
    pad = pad_;
    anchors = from.count;
    for (int i = 0; i < anchors; ++i) {
      for (int k = 0; k < 8; ++k) {
        upper[i][k] = norm(at[k] - from.x[i]);
      }
    }
  }
  // Is something with these distances at the corners never the nearest in the cell?
  bool beats(const double (&lower)[8]) const {
    for (int i = 0; i < anchors; ++i) {
      bool all = true;
      for (int k = 0; k < 8 && all; ++k) {
        all = lower[k] > upper[i][k] + pad;
      }
      if (all) {
        return true;
      }
    }
    return false;
  }
  // The same for everything within r of a convex set whose point nearest to c is x.
  bool beats(const Vec3& c, const Vec3& x, double r = 0.0) const {
    const Vec3 way = c - x;
    const double len = norm(way);
    if (!(len > r + pad)) {
      return false;
    }
    double lower[8];
    for (int k = 0; k < 8; ++k) {
      lower[k] = dot(way, at[k] - x) / len - r;
    }
    return beats(lower);
  }
  // For everything within r of a circle. Seen from outside the circle is the rim of a disc. Seen
  // from inside, with (a, b) the unit way from c to the circle in the half plane of the axis, its
  // distance is at least a (R - rho) + b h, which is concave because rho is convex and a > 0.
  bool beats_ring(const Vec3& c, const Frame3& f, double R, double r) const {
    const Vec3 l = to_local(f, c);
    const double rho = std::hypot(l.x, l.y);
    if (rho >= R) {
      return beats(c, f.origin + rotate(f, Vec3{l.x * R / rho, l.y * R / rho, 0.0}), r);
    }
    const double len = std::hypot(R - rho, l.z);
    if (!(len > r + pad)) {
      return false;
    }
    double lower[8];
    for (int k = 0; k < 8; ++k) {
      const Vec3 p = to_local(f, at[k]);
      lower[k] = ((R - rho) * (R - std::hypot(p.x, p.y)) + l.z * p.z) / len - r;
    }
    return beats(lower);
  }
  bool beats(const Vec3& c, const Box3& b) const {
    return beats(c, Vec3{std::clamp(c.x, b.lo.x, b.hi.x), std::clamp(c.y, b.lo.y, b.hi.y),
                         std::clamp(c.z, b.lo.z, b.hi.z)});
  }
  bool beats(const Vec3& c, const SurfaceGeom& g, const Vec3& foot) const {
    if (g.kind == SurfaceKind::Plane) {
      return beats(c, foot);
    }
    double lower[8];
```
*… 55 more lines: [src/brep/bricks_build.cpp:108-242](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:108)*
<!-- context:end -->

## Connections
- [[dot-beats()]] - `method` [EXTRACTED]
- [[dot-beats_ring()]] - `method` [EXTRACTED]
- [[dot-feet_of()]] - `references` [EXTRACTED]
- [[dot-measure()]] - `method` [EXTRACTED]
- [[dot-out_of_reach()]] - `references` [EXTRACTED]
- [[dot-start()]] - `method` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[anchors_1]] - `defines` [EXTRACTED]
- [[at_3]] - `defines` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[pad]] - `defines` [EXTRACTED]
- [[upper]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154