---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L327"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:327](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:327)

```cpp
  RoundEnd end(std::uint32_t g, const Rim& rim, bool upper, std::uint32_t& joined) {
    const Wall& wall = walls_[g];
    const Round& round = wall.round;
    if (rim.beyond.empty()) return RoundEnd::Other;
    // Another wall on the same axis?
    bool all_walls = true;
    std::uint32_t other = kNoFeature;
    for (const std::uint32_t f : rim.beyond) {
      const auto found = wall_of_.find(f);
      if (found == wall_of_.end() || (other != kNoFeature && found->second != other)) {
        all_walls = false;
        break;
      }
      other = found->second;
    }
    if (all_walls && other != kNoFeature) {
      const Wall& next = walls_[other];
      if (!same_axis(round, next.round, tol_) || next.material != wall.material) {
        return RoundEnd::Other;
      }
      joined = other;
      const double slope = slope_along(round, next.round);
      if (slope == 0.0) return RoundEnd::Wall;
      return (slope > 0.0) == upper ? RoundEnd::Widens : RoundEnd::Narrows;
    }
    // Flat faces square to the axis?
    for (const std::uint32_t f : rim.beyond) {
      const brep::Face& face = model_.faces[f];
      if (face.surface >= model_.surfaces.size()) return RoundEnd::Other;
      const brep::Surface& s = model_.surfaces[face.surface];
      if (s.kind != brep::SurfaceKind::Plane) return RoundEnd::Other;
      if (norm(cross(s.frame.z, round.z)) > 1e-7) return RoundEnd::Other;
    }
    const double rho = round.radius(rim.w);
    const double step = std::min(std::max(0.02 * rho, 64.0 * tol_), 0.5 * rho);
    int inside = 0;
    int outside = 0;
    for (int i = 0; i < kAround; ++i) {
      const double angle = (i + kOffSeam) * kTurn / kAround;
      inside += on(rim.beyond, round.at(rim.w, rho - step, angle)) ? 1 : 0;
      outside += on(rim.beyond, round.at(rim.w, rho + step, angle)) ? 1 : 0;
    }
    if (outside > 0 && inside == 0) return RoundEnd::Open;
    if (inside == 0 || outside > 0) return RoundEnd::Other;
    if (inside < kAround) return RoundEnd::Step;
    // The flat face is inside the rim all round. Does it fill it?
    if (!on(rim.beyond, round.on_axis(rim.w))) return RoundEnd::Step;
    for (int i = 0; i < kAround; ++i) {
      if (!on(rim.beyond, round.at(rim.w, 0.5 * rho, (i + kOffSeam) * kTurn / kAround))) {
        return RoundEnd::Step;
      }
    }
    return RoundEnd::Flat;
  }
```
<!-- context:end -->

## Connections
- [[dot-Reader()_1]] - `calls` [EXTRACTED]
- [[dot-borders()]] - `calls` [EXTRACTED]
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-ends()]] - `calls` [EXTRACTED]
- [[dot-on()]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[Rim]] - `references` [EXTRACTED]
- [[RoundEnd]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[same_axis()]] - `calls` [EXTRACTED]
- [[slope_along()]] - `calls` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238