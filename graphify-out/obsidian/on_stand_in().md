---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 207"
location: "L859"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# on_stand_in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:859](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:859)

```cpp
Vec3 on_stand_in(const fg::brep::ShortArc& arc, double s) {
  if (!(arc.radius > 0.0)) {
    return arc.from + s * (arc.to - arc.from);
  }
  const Vec3 r0 = arc.from - arc.centre;
  const Vec3 r1 = arc.to - arc.centre;
  const double angle = std::atan2(dot(cross(r0, r1), arc.axis), dot(r0, r1));
  return arc.centre + std::cos(s * angle) * r0 + std::sin(s * angle) * cross(arc.axis, r0);
}
```
<!-- context:end -->

## Connections
- [[ShortArc]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_207