---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L265"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .cover()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:265](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:265)

```cpp
  // ---- 3. how much of the way round the wall goes, and whether it is whole
  void cover(std::uint32_t g) {
    Wall& wall = walls_[g];
    const Round& round = wall.round;
    if (!wall.has_reach || !(wall.hi - wall.lo > tol_)) {
      // A wall without two heights: a cone written with its base circle alone runs to its apex.
      if (wall.rims.size() == 1 && round.k != 0.0) {
        const double apex = -round.r0 / round.k;
        wall.lo = std::min(wall.rims[0].w, apex);
        wall.hi = std::max(wall.rims[0].w, apex);
        wall.has_reach = true;
      } else {
        return;
      }
    }
    double least = 1.0;
    for (const double share : {0.25, 0.5, 0.75}) {
      const double w = wall.lo + share * (wall.hi - wall.lo);
      const double rho = round.radius(w);
      if (!(rho > tol_)) continue;
      int there = 0;
      for (int i = 0; i < kSectors; ++i) {
        there += on(wall.faces, round.at(w, rho, (i + kOffSeam) * kTurn / kSectors)) ? 1 : 0;
      }
      least = std::min(least, static_cast<double>(there) / kSectors);
      if (share == 0.5) wall.covered_mid = static_cast<double>(there) / kSectors;
    }
    wall.covered = least;
    bool full_rims = true;
    for (const Rim& r : wall.rims) full_rims = full_rims && std::abs(r.span - kTurn) <= 1e-6;
    wall.whole = wall.exact && wall.other_borders == 0 && full_rims && wall.covered == 1.0;
    if (wall.whole && wall.rims.size() == 1 && round.k != 0.0) {
      // One rim: the other end must be the apex.
      const double apex = -round.r0 / round.k;
      const double w = wall.rims[0].w + 0.9 * (apex - wall.rims[0].w);
      wall.to_apex = on(wall.faces, round.at(w, round.radius(w), kOffSeam));
      wall.whole = wall.to_apex;
      if (wall.to_apex) {
        wall.lo = std::min(wall.rims[0].w, apex);
        wall.hi = std::max(wall.rims[0].w, apex);
      }
    } else if (wall.whole && wall.rims.size() != 2) {
      wall.whole = false;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-on()]] - `calls` [EXTRACTED]
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238