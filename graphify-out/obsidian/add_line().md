---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# add_line()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:116)

```cpp
// ------------------------------------------------------------------------- exact curves
void add_line(const Vec3& p, const Vec3& direction, const Box3& where, std::vector<Curve>& out,
              double from = -kFar) {
  Curve k;
  k.kind = CurveKind::Line;
  k.f = frame_about(p, direction);
  std::swap(k.f.x, k.f.z);  // a line runs along x
  k.f.y = cross(k.f.z, k.f.x);
  k.closed = false;
  k.lo = from;
  k.hi = kFar;
  const Box3 box = grown(where, 0.01);
  const double o[3] = {p.x, p.y, p.z};
  const double d[3] = {k.f.x.x, k.f.x.y, k.f.x.z};
  const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
  const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
  for (int i = 0; i < 3; ++i) {
    if (std::fabs(d[i]) < 1e-12) {
      if (o[i] < lo[i] || o[i] > hi[i]) return;
      continue;
    }
    const double t0 = (lo[i] - o[i]) / d[i];
    const double t1 = (hi[i] - o[i]) / d[i];
    k.lo = std::max(k.lo, std::min(t0, t1));
    k.hi = std::min(k.hi, std::max(t0, t1));
  }
  if (k.hi > k.lo) out.push_back(k);
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Curve_9]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]
- [[frame_about()]] - `calls` [EXTRACTED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[plane_cylinder()]] - `calls` [EXTRACTED]
- [[vector_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20