---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::settle` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:134)

```cpp
  // Moves a sample to the place of the surface near it that is nearest to x, and returns how far
  // that is from x.
  double settle(const Vec3& x, Sample& q) const {
    SurfacePoint p = point_at(s_, q.at[0], q.at[1]);
    double far = dot(p.at - x, p.at - x);
    for (int round = 0; round < 40; ++round) {
      const Vec3 d = p.at - x;
      const double gu = dot(d, p.u);
      const double gv = dot(d, p.v);
      const double e = dot(p.u, p.u);
      const double f = dot(p.u, p.v);
      const double g = dot(p.v, p.v);
      const bool stay_u = (q.at[0] <= lo_[0] && gu >= 0.0) || (q.at[0] >= hi_[0] && gu <= 0.0);
      const bool stay_v = (q.at[1] <= lo_[1] && gv >= 0.0) || (q.at[1] >= hi_[1] && gv <= 0.0);
      const double det = e * g - f * f;
      double step[2] = {0.0, 0.0};
      if (!stay_u && !stay_v && det > 1e-14 * e * g) {
        step[0] = (f * gv - g * gu) / det;
        step[1] = (f * gu - e * gv) / det;
      } else {
        step[0] = !stay_u && e > 0.0 ? -gu / e : 0.0;
        step[1] = !stay_v && g > 0.0 ? -gv / g : 0.0;
      }
      bool better = false;
      double moved = 0.0;
      for (int half = 0; half < 10 && !better; ++half) {
        const double to[2] = {std::clamp(q.at[0] + step[0], lo_[0], hi_[0]),
                              std::clamp(q.at[1] + step[1], lo_[1], hi_[1])};
        moved = scaled(to, q.at);
        const SurfacePoint n = point_at(s_, to[0], to[1]);
        const double there = dot(n.at - x, n.at - x);
        if (there < far) {
          better = true;
          q.at[0] = to[0];
          q.at[1] = to[1];
          p = n;
          far = there;
        }
        step[0] *= 0.25;
        step[1] *= 0.25;
      }
      if (!better || moved < 1e-13) {
        break;
      }
    }
    q.e = dot(p.u, p.u);
    q.f = dot(p.u, p.v);
    q.g = dot(p.v, p.v);
    return std::sqrt(far);
  }
```
<!-- context:end -->

## Connections
- [[dot-follow()_1]] - `calls` [EXTRACTED]
- [[dot-scaled()]] - `calls` [EXTRACTED]
- [[dot-walk()_2]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Sample_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[point_at()_1]] - `calls` [INFERRED]
- [[simulate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_155