---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L932"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# extract()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:932](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:932)

```cpp
Surface extract(const compile::Program& program, const eval::Evaluator& evaluator,
                const SurfaceOptions& options, JobContext& job) {
  const Vec3 size = program.bounds.hi - program.bounds.lo;
  if (!program.bounds.is_finite() || !(norm(size) > 0.0) || !std::isfinite(norm(size))) {
    Surface none;
    none.note = "the shape has no end: there is no box to draw it in";
    return none;
  }
  Surface out = Builder(program, evaluator, options, job).run();
  const Clock::time_point at = Clock::now();
  cut_at_faces(out, evaluator, job);
  out.times.write += since(at);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-Builder()_2]] - `calls` [EXTRACTED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Surface_10]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[cut_at_faces()]] - `calls` [INFERRED]
- [[since()_5]] - `calls` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263