---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L832"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .patches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::patches` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:832](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:832)

```text
  // The pieces of the freeform faces.
  brep::brick::Patches patches(const brep::brick::Tables& t) {
    brep::brick::Patches o = t.view.patches;
    o.pieces = run_.put(pieces_, t.pieces);
    o.tree = run_.put(piece_tree_, t.piece_tree);
    o.sides = run_.put(trim_sides_, t.trim_sides);
    o.nodes = run_.put(trim_nodes_, t.trim_nodes);
    freeform_ = !t.pieces.empty();
    return o;
  }
```
<!-- context:end -->

## Connections
- [[dot-load()_3]] - `calls` [EXTRACTED]
- [[dot-make()_1]] - `calls` [EXTRACTED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[Engine]] - `method` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Tables_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131