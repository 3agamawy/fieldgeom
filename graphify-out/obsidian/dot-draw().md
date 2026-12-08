---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L332"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# .draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::draw` · in [[engine.cpp]] · [src/api/engine.cpp:332](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:332)

```cpp
  void draw(Way way, const compile::Program& program) {
    const Chosen chosen(keeper.get(), scene, way, threads, use);
    surface = mesh::extract(program, *chosen.evaluator, options, *this);
    chosen.report(use);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159