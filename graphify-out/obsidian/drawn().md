---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# drawn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:92](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:92)

```cpp
// The triangles as the page draws them: the nearest one under the middle of each pixel.
Picture drawn(const fg::mesh::Surface& s, const view::Camera& c) {
  const Plane pl = plane_of(c);
  Picture out(std::size_t{c.width} * c.rows);
  const double stated = std::max(s.tolerance, s.farthest);
  for (std::size_t k = 0; k + 2 < s.triangles.size(); k += 3) {
    const Seen a = seen(pl, s.points[s.triangles[k]]);
    const Seen b = seen(pl, s.points[s.triangles[k + 1]]);
    const Seen d = seen(pl, s.points[s.triangles[k + 2]]);
    const double area =
        (b.column - a.column) * (d.row - a.row) - (b.row - a.row) * (d.column - a.column);
    if (std::abs(area) < 1e-12) continue;
    const double lo_i = std::ceil(std::min({a.column, b.column, d.column}));
    const double hi_i = std::floor(std::max({a.column, b.column, d.column}));
    const double lo_j = std::ceil(std::min({a.row, b.row, d.row}));
    const double hi_j = std::floor(std::max({a.row, b.row, d.row}));
    const long i0 = std::max(0L, static_cast<long>(lo_i));
    const long i1 = std::min(static_cast<long>(c.width) - 1, static_cast<long>(hi_i));
    const long j0 = std::max(0L, static_cast<long>(lo_j));
    const long j1 = std::min(static_cast<long>(c.rows) - 1, static_cast<long>(hi_j));
    for (long j = j0; j <= j1; ++j) {
      for (long i = i0; i <= i1; ++i) {
        const double x = static_cast<double>(i);
        const double y = static_cast<double>(j);
        const double wa = ((b.column - x) * (d.row - y) - (b.row - y) * (d.column - x)) / area;
        const double wb = ((d.column - x) * (a.row - y) - (d.row - y) * (a.column - x)) / area;
        const double wd = 1.0 - wa - wb;
        if (wa < -1e-9 || wb < -1e-9 || wd < -1e-9) continue;
        const double t = wa * a.t + wb * b.t + wd * d.t;
        const std::size_t n = static_cast<std::size_t>(j) * c.width + static_cast<std::size_t>(i);
        if (out.label[n] == kNothing || t < out.t[n]) {
          out.label[n] = kShown;
          out.t[n] = t;
          out.stated[n] = stated;
        }
      }
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `calls` [EXTRACTED]
- [[Camera_5]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[Picture]] - `references` [EXTRACTED]
- [[Surface_20]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[plane_of()]] - `calls` [EXTRACTED]
- [[seen()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374