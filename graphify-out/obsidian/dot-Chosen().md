---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# .Chosen()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:93)

```cpp
  Chosen(GpuKeeper* keeper, const Scene& scene, bool faces, unsigned threads, GpuUse& use) {
    const auto& program = faces ? scene.field() : scene.program;
    if (keeper != nullptr) card = keeper->get(program, threads, use.why);
    if (card != nullptr) {
      before = card->use();
      evaluator = card;
    } else if (faces && scene.exact != nullptr) {
      evaluator = std::make_shared<DesignEvaluator>(scene, threads);
    } else {
      evaluator = eval::make_reference_evaluator(program, threads);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-field()_1]] - `calls` [INFERRED]
- [[dot-get()_1]] - `calls` [INFERRED]
- [[Chosen]] - `method` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse]] - `references` [EXTRACTED]
- [[Scene_16]] - `references` [EXTRACTED]
- [[use_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159