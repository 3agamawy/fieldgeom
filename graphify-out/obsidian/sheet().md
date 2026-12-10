---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# sheet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:100](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:100)

```cpp
// A wavy sheet of about 20 x 20 mm.
BSplineSurface sheet(std::mt19937_64& rng, std::uint32_t du, std::uint32_t dv, std::size_t rows,
                     std::size_t columns, bool rational, double height, bool clamped = true) {
  BSplineSurface s;
  s.degree_u = du;
  s.degree_v = dv;
  s.rows = static_cast<std::uint32_t>(rows);
  for (std::size_t i = 0; i < rows; ++i) {
    for (std::size_t j = 0; j < columns; ++j) {
      const double x = 20.0 * static_cast<double>(i) / static_cast<double>(rows - 1);
      const double y = 20.0 * static_cast<double>(j) / static_cast<double>(columns - 1);
      s.points.push_back(
          {x + draw(rng, -1.0, 1.0), y + draw(rng, -1.0, 1.0), draw(rng, -height, height)});
      if (rational) {
        s.weights.push_back(draw(rng, 0.4, 1.6));
      }
    }
  }
  s.knots_u = some_knots(rng, rows, du, clamped);
  s.knots_v = some_knots(rng, columns, dv, clamped);
  return s;
}
```
<!-- context:end -->

## Connections
- [[BSplineSurface]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_11]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_43]] - `references` [EXTRACTED]
- [[some_knots()]] - `calls` [EXTRACTED]
- [[uint32_t_66]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354