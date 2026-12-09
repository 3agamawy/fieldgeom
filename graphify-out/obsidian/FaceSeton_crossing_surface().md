---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L432"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::on_crossing_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::on_crossing_surface` · in [[face_set.cpp]] · [src/brep/face_set.cpp:432](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:432)

```cpp
// On a surface that passes through itself: is this piece of it the boundary of the solid, or does
// it lie inside? Places beside it know. The distance changes by no more than the way there, so what
// is known there holds here with that much added. Where some are inside and some outside, the
// boundary is here.
void FaceSet::on_crossing_surface(const Vec3& p, double off, const FaceSetQuery& query,
                                  FaceSetSample& out) const {
  double lo = -kInf;
  double hi = kInf;
  bool inside = false;
  bool outside = false;
  const Vec3 q = out.closest.mid();
  for (int k = 0; k < 14 && !(inside && outside); ++k) {
    const Vec3 to = (k % 2 == 0 ? 1.0 : -1.0) * (k < 2 ? out.gradient : kRays[k / 2 - 1]);
    const Vec3 x = q + beside(*data_) * to;
    FaceSetSample there = eval(x, {query.hierarchy, false, false, false});
    const double way = norm(x - p) * (1.0 + 1e-14);
    int around = 0;
    if (!there.lower_ok && !there.upper_ok &&
        follow_ray(*data_, scratch_for(*data_), x, true, around)) {
      // The distance cannot be told from 0 there. The side can.
      around = data_->flip > 0.0 ? around : -around;
      there.lower_ok = around == 0;
      there.upper_ok = around > 0;
      there.value = Interval(0.0);
      outside = outside || around == 0;
      inside = inside || around > 0;
    }
    if (there.lower_ok) {
      lo = std::max(lo, there.value.lo() - way);
      outside = outside || there.value.lo() > 0.0;
    }
    if (there.upper_ok) {
      hi = std::min(hi, there.value.hi() + way);
      inside = inside || there.value.hi() < 0.0;
    }
  }
  if (inside && outside) {
    // Between the two lies the boundary.
    const double most = off + 2.0 * beside(*data_);
    lo = std::max(lo, -most);
    hi = std::min(hi, most);
  }
  out.lower_ok = lo > -kInf;
  out.upper_ok = hi < kInf;
  out.has_closest = inside && outside;
  out.value =
      Interval(out.lower_ok ? std::min(lo, 0.0) : -off, out.upper_ok ? std::max(hi, 0.0) : off);
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_2]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[FaceSetQuery]] - `references` [EXTRACTED]
- [[FaceSetSample]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[beside()_1]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `calls` [EXTRACTED]
- [[scratch_for()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17