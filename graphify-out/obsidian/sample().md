---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 219"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# sample()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:117](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:117)

```cpp
void sample(Ref& r, int per_span) {
  for (const auto& span : r.spans) {
    r.first.push_back(r.ts.size());
    for (int i = 0; i <= per_span; ++i) {
      const double t = span.first + (span.second - span.first) * i / per_span;
      r.ts.push_back(t);
      r.pts.push_back(r.at(t));
    }
  }
  r.first.push_back(r.ts.size());
  Box3 box{r.pts[0], r.pts[0]};
  for (const Vec3& p : r.pts) {
    box = hull(box, Box3{p, p});
  }
  r.size = std::max(1.0, norm(box.hi - box.lo));
}
```
<!-- context:end -->

## Connections
- [[Ref]] - `references` [EXTRACTED]
- [[TEST()_38]] - `calls` [INFERRED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[hyperbola_ref()]] - `calls` [EXTRACTED]
- [[parabola_ref()]] - `calls` [EXTRACTED]
- [[spline_ref()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219