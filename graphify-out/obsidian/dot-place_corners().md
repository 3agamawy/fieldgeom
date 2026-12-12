---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L625"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .place_corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:625](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:625)

```cpp
  // One corner of the drawn surface for every cell that a crossing touches.
  void place_corners() {
    corner_of_.clear();
    cell_of_.clear();
    sheets_.clear();
    std::vector<std::vector<std::uint32_t>> touching;
    for (std::uint32_t i = 0; i < crossings_.size(); ++i) {
      for (const std::uint32_t c : crossings_[i].cells) {
        const auto [it, added] =
            corner_of_.try_emplace(c, static_cast<std::uint32_t>(cell_of_.size()));
        if (added) {
          cell_of_.push_back(c);
          touching.emplace_back();
        }
        std::vector<std::uint32_t>& list = touching[it->second];
        if (list.empty() || list.back() != i) list.push_back(i);
      }
    }
    const std::size_t n = cell_of_.size();
    const double flat = 1e-9 * longest_;
    sheets_.resize(n);
    corners_.assign(n, {});
    std::vector<Vec3> middle(n);
    std::vector<std::vector<Sheet>> joined(n);  // sheets that go on without an edge, as one
    for (std::size_t i = 0; i < n; ++i) {
      for (const std::uint32_t x : touching[i]) {
        const Crossing& k = crossings_[x];
        middle[i] = middle[i] + k.p / static_cast<double>(touching[i].size());
        Sheet* sheet = nullptr;
        for (Sheet& s : sheets_[i]) {
          if (s.patch == k.patch) sheet = &s;
        }
        if (sheet == nullptr) {
          sheets_[i].push_back({k.n, k.p, k.patch, true, 1});
          continue;
        }
        const Vec3 first = sheet->p / sheet->count;
        if (dot(k.n, unit(sheet->n, k.n)) < 1.0 - 1e-12 || std::abs(dot(k.p - first, k.n)) > flat) {
          sheet->flat = false;
        }
        sheet->n = sheet->n + k.n;
        sheet->p = sheet->p + k.p;
        ++sheet->count;
      }
      for (Sheet& s : sheets_[i]) {
        s.n = unit(s.n, {0.0, 0.0, 1.0});
        s.p = s.p / s.count;
        Sheet* same = nullptr;
        for (Sheet& j : joined[i]) {
          if (dot(j.n, s.n) > 0.98) same = &j;
        }
        if (same == nullptr) {
          joined[i].push_back(s);
          continue;
        }
        const double w = static_cast<double>(s.count) / (s.count + same->count);
        same->flat = same->flat && s.flat && dot(same->n, s.n) >= 1.0 - 1e-12 &&
                     std::abs(dot(same->p - s.p, s.n)) <= flat;
        same->n = unit(same->n + w * (s.n - same->n), s.n);
        same->p = same->p + w * (s.p - same->p);
        same->count += s.count;
      }
    }

    // On a smooth surface: the middle of the crossings, led onto the surface.
    std::vector<Vec3> smooth = middle;
    std::vector<std::size_t> curved;
    std::vector<Vec3> led;
    for (std::size_t i = 0; i < n; ++i) {
      if (joined[i].size() == 1 && joined[i][0].flat) continue;
      curved.push_back(i);
      led.push_back(middle[i]);
    }
    field_.project(led, 4);
    for (std::size_t k = 0; k < curved.size(); ++k) {
      if (norm(led[k] - middle[curved[k]]) <= size_of(curved[k])) smooth[curved[k]] = led[k];
    }

    // On a crease or at a corner: where the sheets meet. A curved sheet is replaced by the plane
    // that touches it close to that point, twice.
```
*… 38 more lines: [src/mesh/surface.cpp:624-741](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:624)*
<!-- context:end -->

## Connections
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[dot-size_of()_1]] - `calls` [EXTRACTED]
- [[dot-step()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[meet()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[size_3]] - `calls` [EXTRACTED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179