---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .cut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::cut` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:315](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:315)

```cpp
  // A part of a leaf: one piece, or its two halves.
  void cut(const std::vector<Control>& c, const Stretch2& r, int depth, bool trimmed) {
    if (over_ || boxes_.size() > budget_) {
      over_ = true;
      return;
    }
    if (trimmed && !f_.meets(r.u0, r.u1, r.v0, r.v1)) {
      if (f_.inside(0.5 * (r.u0 + r.u1), 0.5 * (r.v0 + r.v1)) != Tri::Yes) {
        return;
      }
      trimmed = false;
    }
    Box3 box{patch::place(c[0]), patch::place(c[0])};
    for (const Control& k : c) {
      const Vec3 q = patch::place(k);
      box.lo = {std::min(box.lo.x, q.x), std::min(box.lo.y, q.y), std::min(box.lo.z, q.z)};
      box.hi = {std::max(box.hi.x, q.x), std::max(box.hi.y, q.y), std::max(box.hi.z, q.z)};
    }
    const Vec3 centre = 0.5 * (box.lo + box.hi);
    double off = 0.0;
    const Cubic at = fit(c, centre, off);
    // From here on about its own middle.
    Cubic from = at;
    from.c[0][0] = Vec3{};
    const Cubic du = derived(at, 1, 0);
    const Cubic dv = derived(at, 0, 1);
    const Cubic second[3] = {derived(at, 2, 0), derived(at, 1, 1), derived(at, 0, 2)};
    const Range metric[3] = {product(du, du), product(du, dv), product(dv, dv)};
    const double wide = 2.0 * spread(from);
    const double e = std::max(metric[0].middle, 1e-300);
    const double g = std::max(metric[2].middle, 1e-300);
    const double size[3] = {e, std::sqrt(e * g), g};
    double vary[3];
    double loss[3];
    double score[2] = {0.0, 0.0};  // what gets better by cutting across s, and across t
    double uneven = 0.0;
    for (int k = 0; k < 3; ++k) {
      const double most = norm(second[k].c[0][0]) + spread(second[k]);
      const Range own = product(from, second[k]);
      vary[k] = 2.0 * metric[k].off + own.off + across(from, second[k]) +
                1e-5 * (std::fabs(metric[k].middle) + wide * most);
      loss[k] = 2e-6 * most;
      uneven = std::max(uneven, vary[k] / size[k]);
      for (int i = 0; i < 2; ++i) {
        score[i] += (metric[k].with[i] + own.with[i]) / size[k];
      }
    }
    const bool even = uneven < kUneven || uneven < uneven_at(centre);
    // A place is a sum of 16 numbers that is worked out in 12 steps.
    const double rounding = 6e-7 * (wide + norm(at.c[0][0]));
    if (depth < kDeepest && boxes_.size() < kMostPieces &&
        (off > kFit || rounding > kFit || !even)) {
      if (even) {  // it does not follow the face: across the way it wants more than 3
        score[0] = norm(at.c[3][0]) + norm(at.c[3][1]) + norm(at.c[2][0]);
        score[1] = norm(at.c[0][3]) + norm(at.c[1][3]) + norm(at.c[0][2]);
        if (off <= kFit) {  // only too large
          score[0] = e;
          score[1] = g;
        }
      }
      const int by = score[0] >= score[1] ? 0 : 1;
      std::vector<Control> low(size_);
      std::vector<Control> high(size_);
      patch::halve(c.data(), s_.du, s_.dv, by, low.data(), high.data());
      Stretch2 one = r;
      Stretch2 two = r;
      if (by == 0) {
        one.u1 = two.u0 = 0.5 * (r.u0 + r.u1);
      } else {
        one.v1 = two.v0 = 0.5 * (r.v0 + r.v1);
      }
      cut(low, one, depth + 1, trimmed);
      cut(high, two, depth + 1, trimmed);
      return;
    }
    const double error = off + s_.error + rounding;
    const Vec3 more{s_.error, s_.error, s_.error};
    box = {box.lo - more, box.hi + more};
    if (!(error <= kStill)) {
      out_.rest.push_back(box);
```
*… 38 more lines: [src/brep/patch_pieces.cpp:314-431](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:314)*
<!-- context:end -->

## Connections
- [[dot-across()_2]] - `calls` [EXTRACTED]
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[dot-derived()]] - `calls` [EXTRACTED]
- [[dot-fit()_1]] - `calls` [EXTRACTED]
- [[dot-flat()]] - `calls` [EXTRACTED]
- [[dot-product()_3]] - `calls` [EXTRACTED]
- [[dot-run()_16]] - `calls` [EXTRACTED]
- [[dot-spread()_2]] - `calls` [EXTRACTED]
- [[dot-uneven_at()]] - `calls` [EXTRACTED]
- [[dot-up()_1]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[Stretch2]] - `references` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[vector_87]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26