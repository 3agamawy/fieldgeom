---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L552"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# patches_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:552](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:552)

```cpp
const char* patches_of(const Model& m, const Face& face, PatchSurface& out) {
  out = {};
  if (face.surface >= m.surfaces.size()) {
    return "could not be read";
  }
  const Surface& s = m.surfaces[face.surface];
  const char* why = nullptr;
  if (s.kind == SurfaceKind::BSpline) {
    if (s.spline >= m.spline_surfaces.size()) {
      return "is a B-spline surface whose data could not be read";
    }
    why = from_spline(m.spline_surfaces[s.spline], out);
  } else if (s.kind == SurfaceKind::Extrusion || s.kind == SurfaceKind::Revolution) {
    if (s.curve >= m.curves.size()) {
      return "sweeps a curve that could not be read";
    }
    why = s.kind == SurfaceKind::Extrusion ? from_extrusion(m, s, face, out)
                                           : from_revolution(m, s, face, out);
  } else {
    return "is not of a kind that is evaluated";
  }
  if (why != nullptr) {
    return why;
  }
  double most = 0.0;
  double least_w = kInf;
  double most_w = 0.0;
  for (const Control& q : out.points) {
    if (!(q.w > 0.0) || !std::isfinite(q.x + q.y + q.z + q.w)) {
      return "has numbers that are not finite";
    }
    most = std::max({most, std::fabs(q.x / q.w), std::fabs(q.y / q.w), std::fabs(q.z / q.w)});
    least_w = std::min(least_w, q.w);
    most_w = std::max(most_w, q.w);
  }
  if (!(most_w / least_w < 1e6)) {
    return "has weights that are too far apart";
  }
  // Each step of the scheme above is a mean of two numbers no larger than `most`, with a
  // rounding of a few units in the last place.
  out.error = 8.0 * (out.du + out.dv + 4) * kEps * (1.0 + most) * (most_w / least_w);
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-freeform()_1]] - `calls` [INFERRED]
- [[Face_10]] - `references` [EXTRACTED]
- [[Model_15]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[check()]] - `calls` [INFERRED]
- [[from_extrusion()]] - `calls` [EXTRACTED]
- [[from_revolution()]] - `calls` [EXTRACTED]
- [[from_spline()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190