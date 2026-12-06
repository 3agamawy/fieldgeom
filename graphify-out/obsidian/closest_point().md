---
source_file: "src/query/query.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L14"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# closest_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:14](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:14)

```cpp
Closest closest_point(const compile::Program& program, const Vec3& p) {
  const eval::Detail d = eval::evaluate(program, p);
  Closest out;
  out.distance = std::abs(d.sample.value);
  out.error_bound = d.sample.error_bound;
  out.patch = d.sample.patch;
  out.status = d.sample.status;
  if (d.sample.status == eval::Status::Certified && d.has_closest) {
    out.found = true;
    out.point = d.closest.mid();
    out.point_error = rad(d.closest);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-mid()]] - `calls` [INFERRED]
- [[Closest]] - `references` [EXTRACTED]
- [[F11 closest_point gives a point only where the witness check certifies it]] - `rationale_for` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan