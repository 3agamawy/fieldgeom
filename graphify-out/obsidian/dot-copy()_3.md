---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L626"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::copy` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:626](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:626)

```text
  bool copy(brep::Bricks& out, std::string& why) override {
    use();
    out.shape = view_;
    out.shape.fine = nullptr;
    out.slack = view_.slack;
    out.grid = run_.copy(tree_.grid.data(), std::size_t{1} << (3 * view_.grid_level));
    out.nodes = run_.copy(tree_.nodes.data(), std::size_t{8} * tree_.blocks);
    out.cells = run_.copy(tree_.cells.data(), tree_.cell_count);
    out.words = run_.copy(tree_.words.data(), tree_.word_count);
    why = run_.why();
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-copy()_4]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-use()_5]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[string_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131