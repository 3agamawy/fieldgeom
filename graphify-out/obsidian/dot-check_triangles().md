---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L717"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .check_triangles()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:717](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:717)

```cpp
  // Probes the drawn surface. Returns the cells to split around what is too far off.
  std::vector<std::uint32_t> check_triangles() {
    std::vector<Vec3> points = corners_;
    std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> sides;
    std::vector<std::array<std::uint32_t, 7>> of(triangles_.size());
    for (std::size_t t = 0; t < triangles_.size(); ++t) {
      const std::array<std::uint32_t, 3>& c = triangles_[t].c;
      for (std::size_t k = 0; k < 3; ++k) {
        const std::uint32_t a = std::min(c[k], c[(k + 1) % 3]);
        const std::uint32_t b = std::max(c[k], c[(k + 1) % 3]);
        const auto [it, added] =
            sides.try_emplace({a, b}, static_cast<std::uint32_t>(points.size()));
        if (added) points.push_back(0.5 * (corners_[a] + corners_[b]));
        of[t][k] = c[k];
        of[t][3 + k] = it->second;
      }
      of[t][6] = static_cast<std::uint32_t>(points.size());
      points.push_back((corners_[c[0]] + corners_[c[1]] + corners_[c[2]]) / 3.0);
    }
    const std::vector<double> off = field_.upper(points, step());
    out_.probed = points.size();
    out_.farthest = 0.0;
    out_.no_bound = 0;
    for (const double d : off) {
      if (std::isfinite(d)) {
        out_.farthest = std::max(out_.farthest, d);
      } else {
        ++out_.no_bound;
      }
    }
    std::vector<std::uint32_t> again;
    for (std::size_t t = 0; t < triangles_.size(); ++t) {
      triangles_[t].suspect = std::any_of(
          of[t].begin(), of[t].end(), [&](std::uint32_t p) { return !(off[p] <= out_.tolerance); });
      if (!triangles_[t].suspect) continue;
      std::uint32_t most = 1;
      for (const std::uint32_t c : triangles_[t].c) most = std::max(most, cells_[cell_of_[c]].size);
      for (const std::uint32_t c : triangles_[t].c) {
        if (most > 1 && cells_[cell_of_[c]].size == most) again.push_back(cell_of_[c]);
      }
    }
    std::sort(again.begin(), again.end());
    again.erase(std::unique(again.begin(), again.end()), again.end());
    return again;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[dot-step()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[size_3]] - `calls` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]
- [[vector_66]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179