---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 251"
location: "L845"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# to_stand_in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:845](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:845)

```cpp
// How far a point is from what stands in for a part of a curve.
double to_stand_in(const fg::brep::ShortArc& arc, const Vec3& p) {
  if (!(arc.radius > 0.0)) {
    return to_segment(arc.from, arc.to, p);
  }
  const Vec3 v = p - arc.centre;
  const double h = dot(v, arc.axis);
  const Vec3 flat = v - h * arc.axis;
  const bool after = dot(cross(arc.from - arc.centre, flat), arc.axis) >= 0.0;
  const bool before = dot(cross(flat, arc.to - arc.centre), arc.axis) >= 0.0;
  if (after && before) {
    return std::hypot(norm(flat) - arc.radius, h);
  }
  return std::min(norm(p - arc.from), norm(p - arc.to));
}
```
<!-- context:end -->

## Connections
- [[ShortArc]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[cross()_1]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[to_segment()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251