---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L775"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::settle` · in [[patch.cpp]] · [src/brep/patch.cpp:775](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:775)

```cpp
  // Settles a part and returns -1, or says how to cut it: 0 in u, 1 in v.
  int settle(const Part& part, const Control* c) {
    const int du = f_.surface_.du;
    const int dv = f_.surface_.dv;
    // The control point nearest to p is where the search starts.
    std::size_t start = 0;
    double least = kInf;
    Box3 box{{kInf, kInf, kInf}, {-kInf, -kInf, -kInf}};
    for (std::size_t i = 0; i < size_; ++i) {
      const Vec3 q = patch::place(c[i]);
      const double d = dot(q - p_, q - p_);
      if (d < least) {
        least = d;
        start = i;
      }
      box.lo = {std::min(box.lo.x, q.x), std::min(box.lo.y, q.y), std::min(box.lo.z, q.z)};
      box.hi = {std::max(box.hi.x, q.x), std::max(box.hi.y, q.y), std::max(box.hi.z, q.z)};
    }
    if (away(box) - err_ > best_) {
      return -1;
    }
    const Vec3 m = 0.5 * (box.lo + box.hi) - p_;
    const double far = norm(m);
    if (far > 0.0 && along(c, m / far) > best_) {
      return -1;
    }
    double s = static_cast<double>(start / (static_cast<std::size_t>(dv) + 1)) / du;
    double t = static_cast<double>(start % (static_cast<std::size_t>(dv) + 1)) / dv;
    const patch::Jet jet = patch::low_point(c, du, dv, p_, s, t);
    const SurfacePoint at = patch::divided(jet);
    const Vec3 way = p_ - at.at;
    const double r = norm(way);
    const double u = part.u0 + s * (part.u1 - part.u0);
    const double v = part.v0 + t * (part.v1 - part.v0);
    const Tri in = part.cut ? f_.inside(u, v) : Tri::Yes;
    if (in == Tri::Yes) {
      best_ = std::min(best_, r + err_);
    }
    Found here{0.0, in == Tri::Yes ? r + err_ : kInf, at.at, {}, u, v, 0};
    const Vec3 n = cross(at.u, at.v);
    const double len = norm(n);
    // Where the surface shrinks to a point, as on the axis of a dome, one of the two derivatives is
    // nothing but rounding, and so is the normal.
    const double noise = 4.0 * std::max(du, dv) * err_;
    if (len > 10.0 * noise * (norm(at.u) + norm(at.v))) {
      here.normal = n / len;
      const double up = dot(way, here.normal);
      here.side = r > 4.0 * err_ && std::fabs(up) > 0.9 * r ? (up > 0.0 ? 1 : -1) : 0;
    }
    double lower = 0.0;
    if (patch::one_low_point(c, du, dv, p_, jet, r, s, t, err_, lower)) {
      here.lo = std::max(0.0, lower - err_);
      // When the only low point is outside the face, the face's nearest point on this part is on
      // its boundary. So it is when the surface ends there, next to the boundary.
      const std::vector<double>& ku = f_.surface_.ku;
      const std::vector<double>& kv = f_.surface_.kv;
      const bool end =
          ((f_.ends_ & 1) != 0 && u <= ku.front()) || ((f_.ends_ & 2) != 0 && u >= ku.back()) ||
          ((f_.ends_ & 4) != 0 && v <= kv.front()) || ((f_.ends_ & 8) != 0 && v >= kv.back());
      if (in == Tri::Yes || (in == Tri::Maybe && !end)) {
        add(here);
      }
      return -1;
    } else if (r > 0.0) {
      here.lo = std::max(0.0, along(c, -way / r));
      here.lo = std::max(here.lo, lower - err_);
      if (here.lo > best_) {
        return -1;
      }
    }
    --budget_;
    if (here.lo >= best_ - gap() || part.depth >= kDeepest || budget_ < -kBudget) {
      add(here);
      return -1;
    }
    return patch::longer(c, du, dv);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_17]] - `calls` [EXTRACTED]
- [[dot-along()_4]] - `calls` [EXTRACTED]
- [[dot-away()]] - `calls` [EXTRACTED]
- [[dot-gap()]] - `calls` [EXTRACTED]
- [[dot-leaf()_4]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[Part_2]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[PatchSolver]] - `method` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_153