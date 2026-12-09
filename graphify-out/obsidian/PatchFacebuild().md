---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 56"
location: "L567"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# PatchFace::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::build` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:567](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:567)

```cpp
const char* PatchFace::build(PatchSurface surface, double sense, std::span<const BoundaryRun> runs,
                             double tolerance) {
  surface_ = std::move(surface);
  const PatchSurface& s = surface_;
  box_ = box_of(s.points.data(), s.points.size(), 0.0);
  reach_ = 0.0;
  for (const Vec3& q : {box_.lo, box_.hi}) {
    reach_ = std::max({reach_, std::fabs(q.x), std::fabs(q.y), std::fabs(q.z)});
  }
  // How long a step in u and in v is on the surface, on the whole.
  double sum[2] = {0.0, 0.0};
  for (int i = 0; i < 64; ++i) {
    const double a = (i % 8 + 0.5) / 8.0;
    const double b = (i / 8 + 0.5) / 8.0;
    const SurfacePoint q = point_at(s, s.ku.front() + a * (s.ku.back() - s.ku.front()),
                                    s.kv.front() + b * (s.kv.back() - s.kv.front()));
    sum[0] += dot(q.u, q.u) / 64.0;
    sum[1] += dot(q.v, q.v) / 64.0;
  }
  scale_[0] = std::sqrt(sum[0]);
  scale_[1] = std::sqrt(sum[1]);
  if (!(scale_[0] > 0.0) || !(scale_[1] > 0.0) || !std::isfinite(scale_[0] + scale_[1])) {
    return "is on a surface without an extent";
  }
  cut_into_leaves();
  grow(0, static_cast<std::uint32_t>(leaves_.size()));
  if (const char* why = PatchTracer(*this, sense, tolerance).run(runs)) {
    return why;
  }
  side_order_.resize(sides_.size());
  std::iota(side_order_.begin(), side_order_.end(), 0U);
  if (!sides_.empty()) {
    grow_sides(0, static_cast<std::uint32_t>(sides_.size()));
  }
  for (int end = 0; end < 4; ++end) {
    for (int i = 0; i < 33 && (s.open >> end & 1) != 0; ++i) {
      const std::vector<double>& cuts = end < 2 ? s.ku : s.kv;
      const std::vector<double>& other = end < 2 ? s.kv : s.ku;
      const double at = end % 2 == 0 ? cuts.front() : cuts.back();
      const double along = other.front() + (i + 0.5) / 33.0 * (other.back() - other.front());
      if (inside(end < 2 ? at : along, end < 2 ? along : at) == Tri::Yes) {
        return "does not bound it on its surface";
      }
    }
  }
  finish();
  return leaves_.empty() ? "encloses nothing of its surface" : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-PatchTracer()]] - `calls` [EXTRACTED]
- [[dot-cut_into_leaves()]] - `calls` [EXTRACTED]
- [[dot-finish()_1]] - `calls` [EXTRACTED]
- [[dot-grow()]] - `calls` [EXTRACTED]
- [[dot-grow_sides()]] - `calls` [EXTRACTED]
- [[dot-inside()]] - `calls` [EXTRACTED]
- [[BoundaryRun]] - `references` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[point_at()_1]] - `calls` [INFERRED]
- [[span_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56