---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L608"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .swap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::swap` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:608](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:608)

```text
  bool swap(const brep::Bricks& part, std::string& why) override {
    use();
    if (!alone_ || places_ != 1 || !solids_.empty()) {
      why = "only the bricks of one solid where it was read can be swapped";
      return false;
    }
    view_.grid_level = part.shape.grid_level;
    view_.grid = run_.put(tree_.grid, part.grid);
    view_.nodes = run_.put(tree_.nodes, part.nodes);
    view_.cells = run_.put(tree_.cells, part.cells);
    view_.words = run_.put(tree_.words, part.words);
    tree_.blocks = static_cast<unsigned>(part.nodes.size() / 8);
    tree_.cell_count = static_cast<unsigned>(part.cells.size());
    tree_.word_count = static_cast<unsigned>(part.words.size());
    why = run_.why();
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-empty()_1]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-use()_5]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131