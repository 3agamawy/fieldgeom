---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# refill()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:170](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:170)

```cpp
bool refill(SurfaceCells& cells, const compile::Program& program, const eval::Evaluator& evaluator,
            std::span<const Box3> dirty, const CellOptions& options, JobContext& job,
            std::vector<Cell>* looked_at) {
  if (!(cells.size > 0.0) || !program.bounds.is_finite()) return false;
  if (looked_at != nullptr) looked_at->clear();
  if (dirty.empty()) return true;
  Found found;
  bool limited = false;
  std::uint64_t asked = 0;
  if (!descend(program, evaluator, cells.size, cells.levels, options, dirty, job, found, asked,
               limited)) {
    return false;
  }
  cells.asked += asked;
  std::vector<Cell> all;
  std::vector<std::uint8_t> open;
  for (std::size_t n = 0; n < cells.cells.size(); ++n) {
    if (touches_any(cells.box(cells.cells[n]), dirty)) continue;
    all.push_back(cells.cells[n]);
    open.push_back(cells.open[n]);
  }
  all.insert(all.end(), found.cells.begin(), found.cells.end());
  open.insert(open.end(), found.open.begin(), found.open.end());
  sort_together(all, open);
  if (all.size() > options.most) return false;
  if (looked_at != nullptr) {
    *looked_at = std::move(found.cells);
    std::sort(looked_at->begin(), looked_at->end());
  }
  cells.cells = std::move(all);
  cells.open = std::move(open);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-box()_5]] - `calls` [INFERRED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Cell_7]] - `references` [EXTRACTED]
- [[CellOptions]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `references` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[descend()]] - `calls` [EXTRACTED]
- [[sort_together()]] - `calls` [EXTRACTED]
- [[span_23]] - `references` [EXTRACTED]
- [[touches_any()]] - `calls` [EXTRACTED]
- [[vector_73]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246