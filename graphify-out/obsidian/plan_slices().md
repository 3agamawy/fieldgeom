---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 299"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# plan_slices()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:67)

```cpp
Slices plan_slices(const api::Scene& scene, unsigned per_axis, unsigned points) {
  Slices out;
  if (per_axis == 0) {
    out.note = "no slices were asked for";
    return out;
  }
  if (scene.program == nullptr) {
    out.note = "the model has no field: there is nothing to cut";
    return out;
  }
  const Box3 box = scene.program->bounds;
  const Vec3 size = box.hi - box.lo;
  const double longest = std::max({size.x, size.y, size.z});
  if (!std::isfinite(longest) || !(longest > 0.0)) {
    out.note =
        "the field has no box to cut through: a solid has a face of which nothing says "
        "how far it reaches";
    return out;
  }
  points = std::max(points, 2U);
  const double pad = 0.15 * longest;
  const Vec3 centre = 0.5 * (box.lo + box.hi);
  const Vec3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
  const double sizes[3] = {size.x, size.y, size.z};
  const double lows[3] = {box.lo.x, box.lo.y, box.lo.z};
  for (int a = 0; a < 3; ++a) {
    // The plane's own x and y are the two model axes that follow, so that x cross y is the axis.
    const int u = (a + 1) % 3;
    const int v = (a + 2) % 3;
    const double width = sizes[u] + 2 * pad;
    const double height = sizes[v] + 2 * pad;
    const double step = std::max(width, height) / (points - 1);
    for (unsigned k = 0; k < per_axis; ++k) {
      Slice s;
      s.axis = "xyz"[a];
      s.at = lows[a] + (k + 0.5) / per_axis * sizes[a];
      Vec3 origin = centre;
      (a == 0 ? origin.x : a == 1 ? origin.y : origin.z) = s.at;
      s.request.plane = Frame3{origin, axes[u], axes[v], axes[a]};
      s.request.width = width;
      s.request.height = height;
      s.request.nx = std::max(2U, static_cast<unsigned>(std::lround(width / step)) + 1);
      s.request.ny = std::max(2U, static_cast<unsigned>(std::lround(height / step)) + 1);
      out.list.push_back(std::move(s));
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[F13 slices in fg view 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model]] - `rationale_for` [INFERRED]
- [[Scene_11]] - `references` [EXTRACTED]
- [[Slices]] - `references` [EXTRACTED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `shares_data_with` [INFERRED]
- [[view()]] - `calls` [INFERRED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299