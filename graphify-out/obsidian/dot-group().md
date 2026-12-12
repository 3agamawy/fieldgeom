---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# .group()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:136)

```cpp
  // ---- 1. the faces of one round surface that face the same way are one wall
  void group() {
    for (const std::uint32_t f : faces_) {
      if (f >= model_.faces.size()) continue;
      const brep::Face& face = model_.faces[f];
      if (face.surface >= model_.surfaces.size()) continue;
      Round round;
      if (!round_of(model_.surfaces[face.surface], round)) continue;
      const bool material = face.same_sense != set_.info().inside_out;
      std::uint32_t g = 0;
      for (; g < walls_.size(); ++g) {
        if (walls_[g].material == material && same_round(walls_[g].round, round, tol_)) break;
      }
      if (g == walls_.size()) {
        walls_.push_back({});
        walls_[g].round = round;
        walls_[g].material = material;
      }
      walls_[g].faces.push_back(f);
      walls_[g].exact = walls_[g].exact && brep::is_exact(model_, face);
      wall_of_[f] = g;
    }
    for (const std::uint32_t f : faces_) {
      if (f >= model_.faces.size()) continue;
      for (const brep::Loop& loop : model_.faces[f].loops) {
        for (const brep::CoEdge& c : loop.coedges) users_[c.edge].push_back(f);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[round_of()]] - `calls` [EXTRACTED]
- [[same_round()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306