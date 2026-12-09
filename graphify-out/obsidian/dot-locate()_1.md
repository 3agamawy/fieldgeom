---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L455"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .locate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:455](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:455)

```cpp
  // The cell that holds a point given in half units.
  std::uint32_t locate(std::int64_t x, std::int64_t y, std::int64_t z) const {
    const std::int64_t end = std::int64_t{2} * units_;
    if (x < 0 || y < 0 || z < 0 || x >= end || y >= end || z >= end) return kNone;
    std::uint32_t c = 0;
    while (cells_[c].child != kNone) {
      const Cell& k = cells_[c];
      const std::uint32_t half = k.size / 2;
      c = k.child + (x >= 2 * std::int64_t{k.x + half} ? 1U : 0U) +
          (y >= 2 * std::int64_t{k.y + half} ? 2U : 0U) +
          (z >= 2 * std::int64_t{k.z + half} ? 4U : 0U);
    }
    return c;
  }
```
<!-- context:end -->

## Connections
- [[dot-find_crossings()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[int64_t_2]] - `references` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179