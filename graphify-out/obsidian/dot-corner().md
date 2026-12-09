---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L301"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# .corner()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:301](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:301)

```cpp
  // ------------------------------------------------------------------------ 2. the curves
  std::uint32_t corner(const Vec3& p, double slope) {
    const auto cell = [](double v) { return static_cast<std::int64_t>(std::floor(v / 1e-3)); };
    for (int i = 0; i < 8; ++i) {
      const Vec3 q = p + Vec3{(i & 1) != 0 ? kCorner : -kCorner, (i & 2) != 0 ? kCorner : -kCorner,
                              (i & 4) != 0 ? kCorner : -kCorner};
      const auto found = cells_.find({cell(q.x), cell(q.y), cell(q.z)});
      if (found == cells_.end()) continue;
      for (const std::uint32_t c : found->second) {
        if (norm(corners_[c].p - p) > kCorner) continue;
        // Where a curve passes steeply through a surface, the place is known best.
        if (slope > corners_[c].slope) corners_[c] = {p, slope};
        return c;
      }
    }
    corners_.push_back({p, slope});
    const auto id = static_cast<std::uint32_t>(corners_.size() - 1);
    cells_[{cell(p.x), cell(p.y), cell(p.z)}].push_back(id);
    return id;
  }
```
<!-- context:end -->

## Connections
- [[dot-find()_7]] - `calls` [EXTRACTED]
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278