---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# .DesignEvaluator()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:84)

```cpp
  // `boxes`: range() is about the faces, for a program that is made of them.
  DesignEvaluator(const Scene& scene, bool boxes, unsigned threads)
      : formula_(eval::make_reference_evaluator(scene.program, threads)),
```
<!-- context:end -->

## Connections
- [[DesignEvaluator]] - `method` [EXTRACTED]
- [[Scene_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221