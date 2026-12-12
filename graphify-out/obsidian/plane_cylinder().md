---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# plane_cylinder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:154)

```cpp
void plane_cylinder(const Carrier& p, const Carrier& c, const Box3& where,
                    std::vector<Curve>& out) {
  const double lean = dot(p.f.z, c.f.z);
  const double h = dot(p.f.origin - c.f.origin, p.f.z);  // from the axis to the plane
  if (std::fabs(lean) < kSame) {
    if (std::fabs(h) > c.r + kTouch) return;
    const Vec3 foot = c.f.origin + h * p.f.z;
    if (std::fabs(h) > c.r - kTouch) {
      add_line(foot, c.f.z, where, out);
      return;
    }
    const Vec3 side = std::sqrt(c.r * c.r - h * h) * unit(cross(c.f.z, p.f.z));
    add_line(foot + side, c.f.z, where, out);
    add_line(foot - side, c.f.z, where, out);
    return;
  }
  if (std::fabs(lean) < 1e-5) {
    throw Refused{"a flat face and a round one are almost parallel near " + place(c.f.origin)};
  }
  Frame3 f;
  f.origin = c.f.origin + (h / lean) * c.f.z;
  f.z = p.f.z;
  f.y = unit(cross(p.f.z, c.f.z));
  f.x = cross(f.y, f.z);
  add_round(CurveKind::Ellipse, f, c.r / std::fabs(lean), c.r, where, out);
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_9]] - `references` [EXTRACTED]
- [[add_line()]] - `calls` [EXTRACTED]
- [[add_round()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[unit()_3]] - `calls` [EXTRACTED]
- [[vector_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20