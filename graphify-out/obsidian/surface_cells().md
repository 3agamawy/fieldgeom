---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# surface_cells()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:145)

```cpp
SurfaceCells surface_cells(const compile::Program& program, const eval::Evaluator& evaluator,
                           const CellOptions& options, JobContext& job) {
  SurfaceCells out;
  if (!program.bounds.is_finite()) {
    out.note = "the shape has no end: there is no box to lay the grid in";
    return out;
  }
  out.size = cell_size(program, options);
  if (!(out.size > 0.0)) {
    out.note = "the shape has no size";
    return out;
  }
  out.levels = options.levels != 0 ? options.levels : levels_for(program.bounds, out.size);
  Found found;
  if (!descend(program, evaluator, out.size, out.levels, options, {}, job, found, out.asked,
               out.limited)) {
    out.note = out.limited ? "more cells than allowed: ask for larger ones" : "cancelled";
    return out;
  }
  out.cells = std::move(found.cells);
  out.open = std::move(found.open);
  sort_together(out.cells, out.open);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[CellOptions]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `references` [EXTRACTED]
- [[cell_size()]] - `calls` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[descend()]] - `calls` [EXTRACTED]
- [[levels_for()]] - `calls` [EXTRACTED]
- [[sort_together()]] - `calls` [EXTRACTED]
- [[witnesses()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246