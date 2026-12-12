---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# cell_size()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:137](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:137)

```cpp
double cell_size(const compile::Program& program, const CellOptions& options) {
  if (options.size > 0.0 && std::isfinite(options.size)) return options.size;
  const Box3& b = program.bounds;
  if (!b.is_finite()) return 0.0;
  const double longest = std::max({b.hi.x - b.lo.x, b.hi.y - b.lo.y, b.hi.z - b.lo.z});
  return longest > 0.0 ? longest / 256.0 : 0.0;
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[CellOptions]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[surface_cells()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246