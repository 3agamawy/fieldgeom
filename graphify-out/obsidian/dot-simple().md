---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 180"
location: "L331"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# .simple()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::simple` · in [[engine.cpp]] · [src/api/engine.cpp:331](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:331)

```cpp
  // Pieces that run into each other, like the walls and corners of a rounded pocket, have seams
  // that the faces do not have, and the picture from the formula is slow there.
  static bool simple(const compile::Program& design) {
    compile::Formula formula;
    std::string why;
    return design.leaves.size() <= kMostSimple && compile::make_formula(design, formula, why) &&
           formula.plates.empty();
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180