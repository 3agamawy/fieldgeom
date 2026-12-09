---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 108"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_108
---

# .draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::draw` · in [[engine.cpp]] · [src/api/engine.cpp:348](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:348)

```cpp
  void draw(Way way, const compile::Program& program) {
    const Chosen chosen(keeper.get(), kNoCard, scene, way, threads, use);
    surface = mesh::extract(program, *chosen.evaluator, options, *this);
    chosen.report(use);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_11]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_108