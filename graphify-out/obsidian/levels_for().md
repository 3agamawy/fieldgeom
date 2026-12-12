---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# levels_for()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:32)

```cpp
std::uint32_t levels_for(const Box3& bounds, double size) {
  const double longest =
      std::max({bounds.hi.x - bounds.lo.x, bounds.hi.y - bounds.lo.y, bounds.hi.z - bounds.lo.z});
  std::uint32_t levels = 0;
  while (levels < kMostLevels && std::ldexp(size, static_cast<int>(levels)) < longest) ++levels;
  return levels;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[surface_cells()]] - `calls` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246