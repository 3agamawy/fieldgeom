---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L399"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# .stretches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:399](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:399)

```cpp
  // --------------------------------------------------------------------- 3. the stretches
  void stretches() {
    std::vector<Split> splits;
    std::vector<Vec3> places;
    for (std::uint32_t n = 0; n < curves_.size(); ++n) {
      const Curve& k = curves_[n];
      Box3 box{k.at(k.lo), k.at(k.lo)};
      const double step = (k.hi - k.lo) / 32.0;
      for (int i = 1; i <= 32; ++i)
        box = hull(box, Box3{k.at(k.lo + i * step), k.at(k.lo + i * step)});
      if (k.kind != CurveKind::Line) box = grown(box, 0.5 * step * k.speed());
      splits.clear();
      places.clear();
      std::unordered_map<std::string, std::vector<Split>>* known = nullptr;
      if (memory_ != nullptr) {
        const std::string key = key_of(k);
        known = memory_->cuts.find(key);
        if (known == nullptr) known = &memory_->cuts.now[key];
      }
      for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
        if (std::binary_search(k.on.begin(), k.on.end(), c)) continue;
        Box3 unused;
        const bool near = std::any_of(users_[c].begin(), users_[c].end(), [&](std::uint32_t i) {
          return overlap(pieces_[i].box, box, unused);
        });
        if (!near) continue;
        const std::size_t before = splits.size();
        if (known == nullptr) {
          crossings(k, k.lo, k.hi, carriers_[c], splits);
        } else {
          std::string key;
          add(key, carriers_[c]);
          const auto [at, fresh] = known->try_emplace(std::move(key));
          if (fresh) crossings(k, k.lo, k.hi, carriers_[c], at->second);
          splits.insert(splits.end(), at->second.begin(), at->second.end());
        }
        for (std::size_t i = before; i < splits.size(); ++i) {
          // Seen from a fitted curve, or along a shallow crossing, a corner is a little off. The
          // three surfaces themselves have it exactly, and every curve that ends there agrees.
          Vec3 p = k.at(splits[i].t);
          if (k.kind == CurveKind::BSpline || splits[i].slope < 0.1) {
            common_point(carriers_[k.on[0]], carriers_[k.on[1]], carriers_[c], p);
          }
          places.push_back(p);
        }
      }
      std::vector<std::pair<double, std::uint32_t>> stops;
      if (!k.closed || k.kind == CurveKind::BSpline) {
        stops.emplace_back(k.lo, corner(k.at(k.lo), -1.0));
        stops.emplace_back(k.hi, corner(k.at(k.hi), -1.0));
      }
      for (std::size_t i = 0; i < splits.size(); ++i) {
        stops.emplace_back(splits[i].t, corner(places[i], splits[i].slope));
      }
      std::sort(stops.begin(), stops.end());
      // One corner can be found several times, a little apart.
      std::vector<std::pair<double, std::uint32_t>> own;
      for (const auto& s : stops) {
        if (own.empty() || own.back().second != s.second ||
            (s.first - own.back().first) * k.speed() > 0.01) {
          own.push_back(s);
        }
      }
      if (k.closed && k.kind != CurveKind::BSpline) {
        if (own.size() > 1 && own.front().second == own.back().second) own.pop_back();
        if (own.empty()) own.emplace_back(k.lo, corner(k.at(k.lo), -1.0));
        own.emplace_back(own.front().first + kTurn, own.front().second);
      }
      for (std::size_t i = 1; i < own.size(); ++i) {
        stretch(n, own[i - 1].first, own[i].first, own[i - 1].second, own[i].second);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-at()]] - `calls` [INFERRED]
- [[dot-corner()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-speed()]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[add()_1]] - `calls` [EXTRACTED]
- [[common_point()]] - `calls` [INFERRED]
- [[crossings()_1]] - `calls` [INFERRED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[key_of()]] - `calls` [EXTRACTED]
- [[overlap()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278