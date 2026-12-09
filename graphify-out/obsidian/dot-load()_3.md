---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L445"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::load` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:445](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:445)

```text
  bool load(const brep::Bricks& b) {
    view_ = b.view();
    view_.grid = run_.put(tree_.grid, b.grid);
    view_.nodes = run_.put(tree_.nodes, b.nodes);
    view_.cells = run_.put(tree_.cells, b.cells);
    view_.words = run_.put(tree_.words, b.words);
    view_.fine = nullptr;
    view_.patches = {};
    if (b.tables != nullptr) {
      view_.patches = patches(*b.tables);
      keep(*b.tables);
    }
    tree_.blocks = static_cast<unsigned>(b.nodes.size() / 8);
    tree_.cell_count = static_cast<unsigned>(b.cells.size());
    tree_.word_count = static_cast<unsigned>(b.words.size());
    return ready();
  }
```
<!-- context:end -->

## Connections
- [[dot-keep()_2]] - `calls` [EXTRACTED]
- [[dot-patches()_1]] - `calls` [EXTRACTED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-ready()]] - `calls` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `calls` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131