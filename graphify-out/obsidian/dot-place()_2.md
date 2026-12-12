---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 116"
location: "L56"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_116
---

# .place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::place` · [bench/freeform_trial.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:56)

```cpp
  // A place of a face, and the surface's normal there.
  template <class Random>
  static bool place(const PatchFace& f, Random& unit, Vec3& at, Vec3& normal) {
    const auto n = static_cast<double>(f.leaves_.size());
    const PatchFace::Leaf& l = f.leaves_[static_cast<std::size_t>(unit() * n)];
    const double u = l.u0 + unit() * (l.u1 - l.u0);
    const double v = l.v0 + unit() * (l.v1 - l.v0);
    if (f.inside(u, v) != Tri::Yes) {
      return false;
    }
    const SurfacePoint q = point_at(f.surface_, u, v);
    const Vec3 c = cross(q.u, q.v);
    at = q.at;
    normal = norm(c) > 0.0 ? c / norm(c) : Vec3{};
    return true;
  }
```
<!-- context:end -->

## Connections
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[cross()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[point_at()_2]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_116