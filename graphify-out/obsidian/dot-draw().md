---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 250"
location: "L375"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_250
---

# .draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::draw` · in [[engine.cpp]] · [src/api/engine.cpp:375](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:375)

```cpp
  void draw(Way way, const compile::Program& program) {
    const Chosen chosen(keeper.get(), kNoCard, scene, way, threads, use);
    mesh::SurfaceOptions asked = options;
    asked.on_round = [this](mesh::Surface s) {
      auto shown = std::make_shared<const mesh::Surface>(std::move(s));
      const std::lock_guard<std::mutex> lock(picture_mutex);
      picture = std::move(shown);
      ++pictures;
    };
    surface = mesh::extract(program, *chosen.evaluator, asked, *this);
    {
      // The solid is there: a picture of it on the way is not needed any more.
      const std::lock_guard<std::mutex> lock(picture_mutex);
      picture.reset();
    }
    chosen.report(use);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_14]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_250