---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L746"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .make_triangles()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:746](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:746)

```cpp
  // The cells around every crossing, as one or two triangles.
  void make_triangles() {
    triangles_.clear();
    struct Four {
      std::array<std::uint32_t, 4> c;
      std::uint32_t crossing;
      std::uint32_t middles;  // where its two diagonals are probed, or kNone
    };
    std::vector<Four> fours;
    std::vector<Vec3> middles;
    for (std::uint32_t x = 0; x < crossings_.size(); ++x) {
      std::vector<std::uint32_t> ring;
      for (const std::uint32_t c : crossings_[x].cells) {
        const std::uint32_t corner = corner_of_.at(c);
        if (std::find(ring.begin(), ring.end(), corner) == ring.end()) ring.push_back(corner);
      }
      if (ring.size() == 3) triangles_.push_back({{ring[0], ring[1], ring[2]}, x});
      if (ring.size() != 4) continue;
      const bool flat = std::all_of(ring.begin(), ring.end(), [&](std::uint32_t c) {
        return std::abs(dot(corners_[c] - crossings_[x].p, crossings_[x].n)) <=
               1e-3 * out_.tolerance;
      });
      fours.push_back({{ring[0], ring[1], ring[2], ring[3]}, x, kNone});
      if (flat) continue;  // both diagonals lie in it
      fours.back().middles = static_cast<std::uint32_t>(middles.size());
      middles.push_back(0.5 * (corners_[ring[0]] + corners_[ring[2]]));
      middles.push_back(0.5 * (corners_[ring[1]] + corners_[ring[3]]));
    }
    // Four corners can be cut along either diagonal. The one that turns a triangle over is
    // wrong, and of two good ones the better is the one that stays closer to the surface.
    const std::vector<double> off = field_.upper(middles, step());
    for (std::size_t i = 0; i < fours.size(); ++i) {
      const std::array<std::uint32_t, 4>& c = fours[i].c;
      const Vec3& n = crossings_[fours[i].crossing].n;
      const auto turned = [&](std::uint32_t p, std::uint32_t q, std::uint32_t r) {
        const Vec3 k = cross(corners_[q] - corners_[p], corners_[r] - corners_[p]);
        return dot(k, n) < -1e-12 * longest_ * longest_ ? 1 : 0;
      };
      const int bad02 = turned(c[0], c[1], c[2]) + turned(c[0], c[2], c[3]);
      const int bad13 = turned(c[0], c[1], c[3]) + turned(c[1], c[2], c[3]);
      bool first = norm(corners_[c[0]] - corners_[c[2]]) <= norm(corners_[c[1]] - corners_[c[3]]);
      const std::uint32_t m = fours[i].middles;
      if (m != kNone && off[m] != off[m + 1]) first = off[m] < off[m + 1];
      if (bad02 != bad13) first = bad02 < bad13;
      if (first) {
        triangles_.push_back({{c[0], c[1], c[2]}, fours[i].crossing});
        triangles_.push_back({{c[0], c[2], c[3]}, fours[i].crossing});
      } else {
        triangles_.push_back({{c[0], c[1], c[3]}, fours[i].crossing});
        triangles_.push_back({{c[1], c[2], c[3]}, fours[i].crossing});
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[dot-step()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[size_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179