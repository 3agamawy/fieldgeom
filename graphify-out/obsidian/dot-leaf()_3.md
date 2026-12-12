---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# .leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchRay::leaf` · in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:97)

```cpp
  bool leaf(const PatchFace::Leaf& l, std::vector<PatchCrossing>& out) {
    const int du = f_.surface_.du;
    const int dv = f_.surface_.dv;
    // The control points as seen along the ray: to the right of it, above it, along it.
    Control* c = room(0);
    for (std::size_t i = 0; i < size_; ++i) {
      const Control& q = f_.points_[l.first + i];
      const Vec3 d{q.x - p_.x * q.w, q.y - p_.y * q.w, q.z - p_.z * q.w};
      c[i] = {dot(d, right_), dot(d, up_), dot(d, way_), q.w};
    }
    // The margin as a share of the leaf.
    double across[2] = {0.0, 0.0};
    for (int i = 0; i < 9; ++i) {
      const SurfacePoint q =
          patch::divided(patch::evaluate(c, du, dv, 0.5 * (i % 3), 0.5 * (i / 3)));
      across[0] += norm(q.u) / 9.0;
      across[1] += norm(q.v) / 9.0;
    }
    double collar[2];
    for (const int k : {0, 1}) {
      collar[k] = across[k] > 0.0 ? std::clamp(2.0 * margin_ / across[k], 1e-9, 0.1) : 0.1;
      patch::keep(c, du, dv, k, -collar[k], 1.0 + collar[k]);
    }
    Part parts[kMostParts];
    parts[0] = {0.0, 1.0, 0.0, 1.0, 0};
    int count = 1;
    while (count > 0) {
      const Part part = parts[--count];
      c = room(count);
      double at[2] = {0.0, 0.0};
      PatchCrossing x;
      switch (look(c, at, x)) {
        case Look::Nothing:
          continue;
        case Look::Unsure:
          return false;
        case Look::Found: {
          // Where in the leaf: from 0 to 1 without the collar.
          const double s = part.s0 + at[0] * (part.s1 - part.s0);
          const double t = part.t0 + at[1] * (part.t1 - part.t0);
          const double in[2] = {s * (1.0 + 2.0 * collar[0]) - collar[0],
                                t * (1.0 + 2.0 * collar[1]) - collar[1]};
          if (std::min(in[0], 1.0 - in[0]) < collar[0] ||
              std::min(in[1], 1.0 - in[1]) < collar[1] || std::fabs(x.t) <= 4.0 * err_) {
            return false;
          }
          if (x.t > 0.0) {
            x.at = p_ + x.t * way_;
            x.in = l.cut ? f_.inside(l.u0 + in[0] * (l.u1 - l.u0), l.v0 + in[1] * (l.v1 - l.v0))
                         : Tri::Yes;
            out.push_back(x);
          }
          continue;
        }
        case Look::Cut:
          break;
      }
      if (part.depth >= kDeepest || --budget_ < 0) {
        return false;
      }
      const int by = patch::longer(c, du, dv);
      Part half[2] = {part, part};
      ++half[0].depth;
      ++half[1].depth;
      if (by == 0) {
        half[0].s1 = half[1].s0 = 0.5 * (part.s0 + part.s1);
      } else {
        half[0].t1 = half[1].t0 = 0.5 * (part.t0 + part.t1);
      }
      Control* low = room(kMostParts);
      Control* high = room(kMostParts + 1);
      patch::halve(c, du, dv, by, low, high);
      for (const int k : {0, 1}) {
        const Control* kept = k == 0 ? low : high;
        std::copy(kept, kept + size_, room(count));
        parts[count++] = half[k];
      }
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-look()]] - `calls` [INFERRED]
- [[dot-room()_1]] - `calls` [EXTRACTED]
- [[dot-run()_17]] - `calls` [EXTRACTED]
- [[Leaf_4]] - `references` [EXTRACTED]
- [[PatchCrossing]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[PatchRay]] - `method` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158