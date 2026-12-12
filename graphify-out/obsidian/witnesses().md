---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L502"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# witnesses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:502](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:502)

```cpp
WitnessCache witnesses(const compile::Program& program, const eval::Evaluator& evaluator,
                       const WitnessOptions& options, JobContext& job) {
  WitnessCache out;
  out.cells = surface_cells(program, evaluator, cell_options(options), job);
  out.asked = out.cells.asked;
  if (out.cells.cells.empty()) {
    out.note = out.cells.note.empty() ? "the field has no surface" : out.cells.note;
    return out;
  }
  out.tolerance = tolerance_of(options, out.cells.size);
  Made made;
  if (!make(out.cells.cells, out.cells, evaluator, out.tolerance, options.within_mm, job, made)) {
    out = WitnessCache{};
    out.note = "cancelled";
    return out;
  }
  out.points = std::move(made.points);
  out.open = std::move(made.open);
  out.asked += made.asked;
  if (options.pieces && !find_ends(out.points, evaluator, options.within_mm, hair_of(out.tolerance),
                                   job, out.asked)) {
    out = WitnessCache{};
    out.note = "cancelled";
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[WitnessOptions]] - `references` [EXTRACTED]
- [[cell_options()]] - `calls` [EXTRACTED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[hair_of()]] - `calls` [EXTRACTED]
- [[make()]] - `calls` [EXTRACTED]
- [[surface_cells()]] - `calls` [INFERRED]
- [[tolerance_of()]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246