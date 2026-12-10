---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L269"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# mirrored()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:269](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:269)

```cpp
// A mirrored solid, still with its material inside.
Model mirrored(Model m) {
  const auto flip = [](Vec3& v) { v.x = -v.x; };
  const auto flip_frame =
      [&](Frame3& f) {  // y is turned round as well: the frame stays right-handed
        flip(f.origin);
        flip(f.x);
        flip(f.z);
        f.y = cross(f.z, f.x);
      };
  for (brep::Vertex& v : m.vertices) flip(v.point);
  for (brep::Surface& s : m.surfaces) flip_frame(s.frame);
  for (brep::Curve& c : m.curves) {
    if (c.kind == brep::CurveKind::Line) {
      flip_frame(c.frame);
      continue;
    }
    // The curve has to run through the mirrored points at the same parameters.
    flip(c.frame.origin);
    flip(c.frame.x);
    flip(c.frame.y);
    c.frame.z = cross(c.frame.x, c.frame.y);
  }
  for (brep::BSplineCurve& b : m.splines) std::for_each(b.points.begin(), b.points.end(), flip);
  // A loop has the face on its left again when it runs the other way.
  for (brep::Face& f : m.faces) {
    for (brep::Loop& l : f.loops) {
      std::reverse(l.coedges.begin(), l.coedges.end());
      for (brep::CoEdge& c : l.coedges) c.reversed = !c.reversed;
    }
  }
  return m;
}
```
<!-- context:end -->

## Connections
- [[Model_27]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [EXTRACTED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts