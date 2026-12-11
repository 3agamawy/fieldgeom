---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .walk()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::walk` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:247](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:247)

```cpp
  // Follows an edge from a sample to the end t = `to`. A new piece starts where the edge passes
  // the place where the surface closes on itself.
  const char* walk(const BoundaryRun& r, const Sample& from, double to,
                   std::vector<std::vector<Sample>>& out) {
    out.assign(1, {from});
    const double way = to > from.t ? 1.0 : -1.0;
    const double full = 1.0 / std::max(r.steps, 4);
    double step = full;
    while (way * (to - out.back().back().t) > 0.0) {
      if (++samples_ > kMostSamples) {
        return "is too long to be followed on its surface";
      }
      Sample& last = out.back().back();
      Sample next = last;
      next.t = last.t + way * step;
      if (way * (to - next.t) < 0.25 * step) {
        next.t = to;
      }
      Vec3 x;
      if (!r.at(next.t, x)) {
        return "has an edge that cannot be followed";
      }
      Sample half = last;
      half.t = 0.5 * (last.t + next.t);
      Vec3 m;
      if (!r.at(half.t, m)) {
        return "has an edge that cannot be followed";
      }
      double on = 0.0;
      double flat = 0.0;
      const bool there = settle(m, half) <= near_;
      if (there) {
        next.at[0] = half.at[0];
        next.at[1] = half.at[1];
      }
      const bool here = there && settle(x, next) <= near_;
      if (here) {
        stray(last, next, half, on, flat);
      }
      if (here && (straight(on, flat) || step < 1e-7)) {
        const double off = 2.0 * flat;
        last.off = way > 0.0 ? off : last.off;
        next.off = way > 0.0 ? 0.0 : off;
        out.back().push_back(next);
        step = std::min(full, 2.0 * step);
        continue;
      }
      if (step > 1e-7) {
        step *= 0.5;
        continue;
      }
      // The surface ends here. Where it closes on itself the edge goes on at the other side.
      bool over = false;
      for (const int k : {0, 1}) {
        const double width = hi_[k] - lo_[k];
        const bool low = last.at[k] - lo_[k] < 1e-3 * width;
        const bool high = hi_[k] - last.at[k] < 1e-3 * width;
        if (over || !closed_[k] || (!low && !high)) {
          continue;
        }
        Sample other = last;
        other.at[k] = low ? hi_[k] : lo_[k];
        other.off = 0.0;
        const double entered = other.at[k];
        if (settle(x, other) <= near_ && std::fabs(other.at[k] - entered) < 0.1 * width) {
          last.at[k] = low ? lo_[k] : hi_[k];
          Sample start = other;
          start.at[k] = entered;
          start.t = other.t = next.t;
          out.push_back({start});
          over = true;
        }
      }
      // Where it runs together in a point, the edge goes on from that point in another direction.
      for (int k = 0; k < 2 && !over; ++k) {
        for (int side = 0; side < 2 && !over; ++side) {
          const double end = side == 0 ? lo_[k] : hi_[k];
          if (!point_[k][side] ||
              norm(at_side(k, end, 0.5) - point_at(s_, last.at[0], last.at[1]).at) > 10.0 * near_) {
            continue;
```
*… 26 more lines: [src/brep/patch_trim.cpp:245-350](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:245)*
<!-- context:end -->

## Connections
- [[dot-at_side()]] - `calls` [EXTRACTED]
- [[dot-follow()_1]] - `calls` [EXTRACTED]
- [[dot-settle()_2]] - `calls` [EXTRACTED]
- [[dot-straight()]] - `calls` [EXTRACTED]
- [[dot-stray()]] - `calls` [EXTRACTED]
- [[BoundaryRun]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Sample_2]] - `references` [EXTRACTED]
- [[point_at()_2]] - `calls` [INFERRED]
- [[vector_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155