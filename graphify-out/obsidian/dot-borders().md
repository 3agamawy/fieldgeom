---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .borders()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:166)

```cpp
  // ---- 2. the borders of a wall: rims, and whatever else cuts it
  void borders(std::uint32_t g) {
    Wall& wall = walls_[g];
    const Round& round = wall.round;
    std::map<std::uint32_t, std::uint32_t> uses;  // edge -> uses by the wall's own faces
    const auto reach = [&](std::uint32_t vertex) {
      if (vertex >= model_.vertices.size()) return;
      const double w = round.along(model_.vertices[vertex].point);
      wall.lo = wall.has_reach ? std::min(wall.lo, w) : w;
      wall.hi = wall.has_reach ? std::max(wall.hi, w) : w;
      wall.has_reach = true;
    };
    for (const std::uint32_t f : wall.faces) {
      for (const brep::Loop& loop : model_.faces[f].loops) {
        if (loop.coedges.empty()) reach(loop.vertex);
        for (const brep::CoEdge& c : loop.coedges) {
          ++uses[c.edge];
          if (c.edge < model_.edges.size()) {
            reach(model_.edges[c.edge].v0);
            reach(model_.edges[c.edge].v1);
          }
        }
      }
    }
    for (const auto& [e, count] : uses) {
      if (count != 1) continue;  // a seam, or the line between two faces of the wall
      double w = 0.0;
      double span = 0.0;
      if (!rim(round, e, w, span)) {
        ++wall.other_borders;
        continue;
      }
      auto at = std::find_if(wall.rims.begin(), wall.rims.end(),
                             [&](const Rim& r) { return std::abs(r.w - w) <= tol_; });
      if (at == wall.rims.end()) {
        wall.rims.push_back({});
        at = wall.rims.end() - 1;
        at->w = w;
      }
      at->span += span;
      at->edges.push_back(e);
      for (const std::uint32_t f : users_[e]) {
        const auto own = wall_of_.find(f);
        if (own != wall_of_.end() && own->second == g) continue;
        if (std::find(at->beyond.begin(), at->beyond.end(), f) == at->beyond.end()) {
          at->beyond.push_back(f);
        }
      }
    }
    std::sort(wall.rims.begin(), wall.rims.end(),
              [](const Rim& a, const Rim& b) { return a.w < b.w; });
    for (Rim& r : wall.rims) std::sort(r.beyond.begin(), r.beyond.end());
  }
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[dot-rim()]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238