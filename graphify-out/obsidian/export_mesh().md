---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 246"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# export_mesh()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:113](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:113)

```cpp
ExportMesh export_mesh(const compile::Program& program, const eval::Evaluator& evaluator,
                       const ExportOptions& options, JobContext& job) {
  ExportMesh out;
  const Box3& bounds = program.bounds;
  const Vec3 extent = bounds.hi - bounds.lo;
  const double longest = std::max({extent.x, extent.y, extent.z});
  if (program.tape.empty() || !std::isfinite(longest) || !(longest > 0.0)) {
    out.note = "the shape has no end or no size: there is no grid for it";
    return out;
  }
  view::CellOptions cells_how;
  cells_how.size = options.cell > 0.0 ? options.cell : longest / 96.0;
  cells_how.within_mm = options.within_mm;
  cells_how.most = options.most;
  job.report("cells", 0.0);
  const view::SurfaceCells cells = view::surface_cells(program, evaluator, cells_how, job);
  out.asked = cells.asked;
  out.cell = cells.size;
  if (cells.limited || !cells.note.empty() || cells.cells.empty()) {
    out.note = cells.note.empty() ? "the surface passes through no cell" : cells.note;
    return out;
  }
  const double h = cells.size;
  const auto place = [&](std::int32_t i, std::int32_t j, std::int32_t k) {
    return Vec3{i * h, j * h, k * h};
  };

  // ---- the sign at every grid point of a cell the surface may pass through
  std::unordered_map<std::uint64_t, std::uint32_t> corner_of;
  std::vector<std::array<std::int32_t, 3>> corners;
  std::vector<Vec3> corner_points;
  corner_of.reserve(cells.cells.size() * 2);
  for (const view::Cell& c : cells.cells) {
    for (int d = 0; d < 8; ++d) {
      const std::int32_t i = c.i + (d & 1);
      const std::int32_t j = c.j + ((d >> 1) & 1);
      const std::int32_t k = c.k + ((d >> 2) & 1);
      if (corner_of.try_emplace(key(i, j, k), static_cast<std::uint32_t>(corners.size())).second) {
        corners.push_back({i, j, k});
        corner_points.push_back(place(i, j, k));
      }
    }
  }
  job.report("signs", 0.2);
  std::vector<eval::Sample> at_corner;
  ask(evaluator, corner_points, false, options.within_mm, at_corner, out.asked);
  if (job.cancelled()) {
    out.note = "cancelled";
    return out;
  }
  std::vector<std::uint8_t> inside(corners.size());
  for (std::size_t c = 0; c < corners.size(); ++c) {
    const eval::Sample& s = at_corner[c];
    inside[c] = s.value < 0.0 ? 1 : 0;
    if (s.status == eval::Status::Unknown || !(std::abs(s.value) > s.error_bound)) ++out.uncertain;
  }

  // ---- the grid lines between two signs, and where the surface crosses each
  struct Line {
    std::uint32_t from = 0;  // the grid point with the lower coordinate
    std::uint32_t to = 0;
    std::uint8_t axis = 0;
  };
  std::vector<Line> lines;
  for (std::uint32_t c = 0; c < corners.size(); ++c) {
    for (std::uint8_t axis = 0; axis < 3; ++axis) {
      std::array<std::int32_t, 3> next = corners[c];
      ++next[axis];
      const auto found = corner_of.find(key(next[0], next[1], next[2]));
      if (found != corner_of.end() && inside[c] != inside[found->second]) {
        lines.push_back({c, found->second, axis});
      }
    }
  }
  // The false position rule, with the side that stays halved (Illinois): the field is close to
  // a straight line near the surface, so a few rounds reach the last digits.
  struct Bracket {
    double lo = 0.0, hi = 1.0;  // along the line, from `from` to `to`
    double flo = 0.0, fhi = 0.0;
    double t = 0.5;
```
*… 320 more lines: [src/mesh/export.cpp:113-512](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:113)*
<!-- context:end -->

## Connections
- [[12. Sharp edges in export and utility meshes_1]] - `references` [INFERRED]
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[ExportMesh]] - `references` [EXTRACTED]
- [[ExportOptions]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[ask()_2]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[key()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[onto()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246