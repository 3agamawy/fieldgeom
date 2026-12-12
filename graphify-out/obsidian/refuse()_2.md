---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L365"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# refuse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:365](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:365)

```cpp
// Why a B-spline curve's numbers describe no curve that is evaluated, or nullptr.
const char* refuse(const BSplineCurve& c, bool any_degree = false) {
  const std::size_t n = c.points.size();
  if (c.degree < 1) {
    return "is a B-spline curve of degree 0";
  }
  if (c.degree > kMaxCurveDegree && !any_degree) {
    return "is a B-spline curve of a degree above 16, the highest that is evaluated";
  }
  if (n <= c.degree || c.knots.size() != n + c.degree + 1) {
    return "is a B-spline curve whose knots do not fit its points";
  }
  if (!c.weights.empty() && c.weights.size() != n) {
    return "is a B-spline curve whose weights do not fit its points";
  }
  for (const Vec3& p : c.points) {
    if (!is_finite(p)) {
      return "is a B-spline curve with a value that is not a finite number";
    }
  }
  for (const double w : c.weights) {
    if (!std::isfinite(w)) {
      return "is a B-spline curve with a value that is not a finite number";
    }
    if (!(w > 0.0)) {
      return "is a B-spline curve with a weight that is not positive";
    }
  }
  for (std::size_t i = 0; i < c.knots.size(); ++i) {
    if (!std::isfinite(c.knots[i])) {
      return "is a B-spline curve with a value that is not a finite number";
    }
    if (i > 0 && c.knots[i] < c.knots[i - 1]) {
      return "is a B-spline curve whose knots decrease";
    }
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[add_spline()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[inside_its_points()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[pieces_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6