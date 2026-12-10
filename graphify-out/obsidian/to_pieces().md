---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# to_pieces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:57)

```cpp
// A B-spline curve's control points as those of its pieces between two knots, degree + 1 for each.
// `line` holds its points with their weights, `step` apart.
void to_pieces(const Control* line, std::size_t step, std::size_t count, int degree,
               const std::vector<double>& knots, std::vector<Control>& out) {
  Control d[kMaxSurfaceDegree + 1];
  const auto p = static_cast<std::size_t>(degree);
  for (std::size_t k = p; k < count; ++k) {
    const double a = knots[k];
    const double b = knots[k + 1];
    if (!(b > a)) {
      continue;
    }
    // Control point number j is what de Boor's scheme gives when it is fed a in some of its
    // steps and b in j of them. Both lie between the two knots, so every step is a mean.
    for (std::size_t j = 0; j <= p; ++j) {
      for (std::size_t i = 0; i <= p; ++i) {
        d[i] = line[(k - p + i) * step];
      }
      for (std::size_t r = 1; r <= p; ++r) {
        const double t = r <= j ? b : a;
        for (std::size_t i = p; i >= r; --i) {
          const std::size_t at = k - p + i;
          d[i] = mix(d[i - 1], d[i], (t - knots[at]) / (knots[at + p - r + 1] - knots[at]));
        }
      }
      out.push_back(d[p]);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[from_spline()]] - `calls` [EXTRACTED]
- [[mix()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]
- [[size_t_13]] - `references` [EXTRACTED]
- [[vector_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190