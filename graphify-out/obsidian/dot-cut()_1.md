---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L236"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .cut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::cut` · [bench/freeform_trial.cpp:236](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:236)

```cpp
  // The stretch `r` of a leaf: one piece, or its two halves.
  template <class Flat>
  static void cut(const PatchFace& f, const PatchFace::Leaf& l, const double (&r)[4], int depth,
                  bool trimmed, std::uint32_t root, const Flat& flat, const Vec3& centre,
                  trial::Part& out, std::vector<Box>& boxes) {
    const PatchSurface& s = f.surface_;
    const double u[2] = {l.u0 + r[0] * (l.u1 - l.u0), l.u0 + r[1] * (l.u1 - l.u0)};
    const double v[2] = {l.v0 + r[2] * (l.v1 - l.v0), l.v0 + r[3] * (l.v1 - l.v0)};
    if (trimmed && !f.meets(u[0], u[1], v[0], v[1])) {
      if (f.inside(0.5 * (u[0] + u[1]), 0.5 * (v[0] + v[1])) != Tri::Yes) {
        return;
      }
      trimmed = false;
    }
    double off = 0.0;
    Cubic at = fit(&f.points_[l.first], s, r, off);
    const Vec3 c = at.c[0][0];
    at.c[0][0] = Vec3{};
    const Cubic du = derived(at, 1, 0);
    const Cubic dv = derived(at, 0, 1);
    const Cubic second[3] = {derived(at, 2, 0), derived(at, 1, 1), derived(at, 0, 2)};
    const Range metric[3] = {product(du, du), product(du, dv), product(dv, dv)};
    const double wide = 2.0 * spread(at);
    double vary[3];
    double loss[3];
    const double e = std::max(metric[0].middle, 1e-300);
    const double g = std::max(metric[2].middle, 1e-300);
    const double size[3] = {e, std::sqrt(e * g), g};
    double score[2] = {0.0, 0.0};  // what would get better by cutting across s, and across t
    for (int k = 0; k < 3; ++k) {
      const double most = norm(second[k].c[0][0]) + spread(second[k]);
      const Range own = product(at, second[k]);
      vary[k] = 2.0 * metric[k].off + own.off + across(at, second[k]) +
                1e-5 * (metric[k].middle + wide * most);
      loss[k] = 2e-6 * most;
      for (int i = 0; i < 2; ++i) {
        score[i] += (2.0 * metric[k].with[i] + 2.0 * own.with[i]) / size[k];
      }
    }
    const double uneven[3] = {vary[0] / size[0], vary[1] / size[1], vary[2] / size[2]};
    const bool smooth = std::max({uneven[0], uneven[1], uneven[2]}) < kUneven;
    if (depth < kDeepest && out.pieces.size() < kMost && (off > kFit || !smooth)) {
      if (smooth) {
        score[0] = norm(at.c[3][0]) + norm(at.c[3][1]) + norm(at.c[2][0]);
        score[1] = norm(at.c[0][3]) + norm(at.c[1][3]) + norm(at.c[0][2]);
      }
      const double mid_u = 0.5 * (r[0] + r[1]);
      const double mid_v = 0.5 * (r[2] + r[3]);
      const bool in_u = score[0] >= score[1];
      const double one[4] = {r[0], in_u ? mid_u : r[1], r[2], in_u ? r[3] : mid_v};
      const double two[4] = {in_u ? mid_u : r[0], r[1], in_u ? r[2] : mid_v, r[3]};
      cut(f, l, one, depth + 1, trimmed, root, flat, centre, out, boxes);
      cut(f, l, two, depth + 1, trimmed, root, flat, centre, out, boxes);
      return;
    }
    trial::Piece p{};
    p.centre[0] = c.x;
    p.centre[1] = c.y;
    p.centre[2] = c.z;
    for (int k = 0; k < 16; ++k) {
      const Vec3 q = at.c[k / 4][k % 4];
      p.c[k / 4][k % 4][0] = static_cast<float>(q.x);
      p.c[k / 4][k % 4][1] = static_cast<float>(q.y);
      p.c[k / 4][k % 4][2] = static_cast<float>(q.z);
    }
    p.uv[0] = static_cast<float>(flat(0.5 * (u[0] + u[1]), 0));
    p.uv[1] = static_cast<float>(flat(u[1], 0) - flat(u[0], 0));
    p.uv[2] = static_cast<float>(flat(0.5 * (v[0] + v[1]), 1));
    p.uv[3] = static_cast<float>(flat(v[1], 1) - flat(v[0], 1));
    for (int k = 0; k < 3; ++k) {
      p.vary[k] = up(vary[k]);
      p.loss[k] = up(loss[k]);
    }
    const double err = off + s.error + 1e-6 * wide;
    p.err = up(err);
    p.root = trimmed ? root : trial::kNone;
    p.ends = ((f.ends_ & 1) != 0 && u[0] <= s.ku.front() ? 1U : 0U) |
             ((f.ends_ & 2) != 0 && u[1] >= s.ku.back() ? 2U : 0U) |
             ((f.ends_ & 4) != 0 && v[0] <= s.kv.front() ? 4U : 0U) |
             ((f.ends_ & 8) != 0 && v[1] >= s.kv.back() ? 8U : 0U);
```
*… 10 more lines: [bench/freeform_trial.cpp:234-323](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:234)*
<!-- context:end -->

## Connections
- [[dot-across()_1]] - `calls` [EXTRACTED]
- [[dot-add()_16]] - `calls` [EXTRACTED]
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[dot-derived()_1]] - `calls` [EXTRACTED]
- [[dot-down()_2]] - `calls` [EXTRACTED]
- [[dot-fit()]] - `calls` [EXTRACTED]
- [[dot-product()_2]] - `calls` [EXTRACTED]
- [[dot-spread()_1]] - `calls` [EXTRACTED]
- [[dot-up()_2]] - `calls` [EXTRACTED]
- [[Box_2]] - `references` [EXTRACTED]
- [[Leaf_6]] - `references` [EXTRACTED]
- [[Part_10]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[vector_60]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210