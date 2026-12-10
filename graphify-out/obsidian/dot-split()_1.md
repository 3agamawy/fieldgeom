---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 37"
location: "L743"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_37
---

# .split()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:743](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:743)

```cpp
  // Loops that bound one connected face go together. From a low point of each loop a straight
  // line of the surface is followed down to the next loop: what lies between is the same face.
  // On a ball or a ring the loops stay together, which changes no distance.
  void split(std::uint32_t carrier, bool out, std::vector<Loop> loops) {
    const Carrier& c = carriers_[carrier];
    std::vector<std::size_t> group(loops.size());
    std::iota(group.begin(), group.end(), std::size_t{0});
    const auto root = [&](std::size_t i) {
      while (group[i] != i) i = group[i];
      return i;
    };
    const bool flat = c.kind == SurfaceKind::Plane;
    if (loops.size() > 1 && (c.kind == SurfaceKind::Sphere || c.kind == SurfaceKind::Torus)) {
      std::fill(group.begin(), group.end(), std::size_t{0});
    } else if (loops.size() > 1) {
      const Vec3 down = flat ? 0.6234898 * c.f.x + 0.7818315 * c.f.y : c.f.z;
      for (std::size_t i = 0; i < loops.size(); ++i) {
        std::vector<std::pair<double, Vec3>> lows;
        for (const Half& h : loops[i].halves) {
          const Edge& e = edges_[h.edge];
          for (const double u : {0.0837, 0.2719, 0.4634, 0.6173, 0.8191, 0.9377}) {
            const Vec3 p = curves_[e.curve].at(e.t0 + u * (e.t1 - e.t0));
            lows.emplace_back(dot(p - c.f.origin, down), p);
          }
        }
        std::sort(lows.begin(), lows.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });
        for (std::size_t tries = 0; tries < std::min<std::size_t>(lows.size(), 6); ++tries) {
          const Vec3 p = lows[tries].second;
          Vec3 side = p - c.f.origin;
          side = side - dot(side, c.f.z) * c.f.z;
          Carrier cut;
          cut.f = frame_about(p, flat ? cross(c.f.z, down) : cross(c.f.z, side));
          std::vector<std::pair<double, std::size_t>> hits;
          std::vector<Split> splits;
          for (std::size_t j = 0; j < loops.size(); ++j) {
            for (const Half& h : loops[j].halves) {
              const Edge& e = edges_[h.edge];
              splits.clear();
              crossings(curves_[e.curve], e.t0, e.t1, cut, splits);
              for (const Split& s : splits) {
                const Vec3 x = curves_[e.curve].at(s.t);
                if (s.slope < 1e-6 || (!flat && dot(x - c.f.origin, side) < 0.0)) continue;
                hits.emplace_back(dot(x - c.f.origin, down), j);
              }
            }
          }
          if (hits.size() % 2 != 0) continue;  // through a corner: try another line
          std::sort(hits.begin(), hits.end());
          for (std::size_t h = 0; h + 1 < hits.size(); h += 2) {
            group[root(hits[h].second)] = root(hits[h + 1].second);
          }
          break;
        }
      }
    }
    std::map<std::size_t, std::size_t> made;
    for (std::size_t i = 0; i < loops.size(); ++i) {
      const auto [at, fresh] = made.emplace(root(i), faces_.size());
      if (fresh) faces_.push_back({carrier, out, {}, use_of(loops[i].halves[0]).probe});
      faces_[at->second].loops.push_back(std::move(loops[i]));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [EXTRACTED]
- [[dot-use_of()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Loop_1]] - `references` [EXTRACTED]
- [[crossings()_2]] - `calls` [INFERRED]
- [[frame_about()]] - `calls` [INFERRED]
- [[uint32_t_63]] - `references` [EXTRACTED]
- [[vector_86]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_37