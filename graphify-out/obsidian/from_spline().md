---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# from_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:114)

```cpp
const char* from_spline(const BSplineSurface& b, PatchSurface& out) {
  if (b.degree_u < 1 || b.degree_v < 1 || b.degree_u > kMaxSurfaceDegree ||
      b.degree_v > kMaxSurfaceDegree) {
    return "has a degree above the highest that is evaluated";
  }
  const std::size_t rows = b.rows;
  const std::size_t columns = rows != 0 ? b.points.size() / rows : 0;
  out.du = static_cast<int>(b.degree_u);
  out.dv = static_cast<int>(b.degree_v);
  if (rows * columns != b.points.size() || !sound(b.knots_u, rows, out.du) ||
      !sound(b.knots_v, columns, out.dv) ||
      (!b.weights.empty() && b.weights.size() != b.points.size())) {
    return "has data that do not fit together";
  }
  std::vector<Control> grid(b.points.size());
  for (std::size_t i = 0; i < grid.size(); ++i) {
    const double w = b.weights.empty() ? 1.0 : b.weights[i];
    if (!(w > 0.0) || !std::isfinite(w) || !is_finite(b.points[i])) {
      return "has a weight that is not positive or a point that is not finite";
    }
    out.rational = out.rational || (!b.weights.empty() && w != b.weights.front());
    grid[i] = weighted(b.points[i], w);
  }
  if (!out.rational) {
    for (std::size_t i = 0; i < grid.size(); ++i) {
      grid[i] = weighted(b.points[i], 1.0);
    }
  }
  // First along v in every row, then along u.
  std::vector<Control> half;
  for (std::size_t i = 0; i < rows; ++i) {
    to_pieces(&grid[i * columns], 1, columns, out.dv, b.knots_v, half);
  }
  const std::size_t wide = half.size() / rows;
  std::vector<Control> whole;
  for (std::size_t j = 0; j < wide; ++j) {
    to_pieces(&half[j], wide, rows, out.du, b.knots_u, whole);
  }
  const std::size_t tall = whole.size() / wide;
  out.ku = cuts_of(b.knots_u, rows, out.du);
  out.kv = cuts_of(b.knots_v, columns, out.dv);
  const auto mu = static_cast<std::size_t>(out.du) + 1;
  const auto mv = static_cast<std::size_t>(out.dv) + 1;
  out.points.reserve(whole.size());
  for (std::size_t i = 0; i < tall; i += mu) {
    for (std::size_t j = 0; j < wide; j += mv) {
      for (std::size_t a = 0; a < mu; ++a) {
        for (std::size_t c = 0; c < mv; ++c) {
          out.points.push_back(whole[(j + c) * tall + i + a]);
        }
      }
    }
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[BSplineSurface]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[cuts_of()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[patches_of()]] - `calls` [EXTRACTED]
- [[sound()]] - `calls` [EXTRACTED]
- [[to_pieces()]] - `calls` [EXTRACTED]
- [[weighted()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116