---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 147"
location: "L819"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# extract()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:819](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:819)

```cpp
Surface extract(const compile::Program& program, const eval::Evaluator& evaluator,
                const SurfaceOptions& options, JobContext& job) {
  const Vec3 size = program.bounds.hi - program.bounds.lo;
  if (!program.bounds.is_finite() || !(norm(size) > 0.0) || !std::isfinite(norm(size))) {
    Surface none;
    none.note = "the shape has no end: there is no box to draw it in";
    return none;
  }
  return Builder(program, evaluator, options, job).run();
}
```
<!-- context:end -->

## Connections
- [[dot-Builder()_1]] - `calls` [EXTRACTED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Surface_22]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[surface.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147