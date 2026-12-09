---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L142"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# .Chosen()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:142](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:142)

```cpp
  Chosen(GpuKeeper* keeper, const char* without, const std::shared_ptr<const Scene>& scene, Way way,
         unsigned threads, GpuUse& use) {
    if (keeper != nullptr) {
      card = keeper->get(scene, way, threads, use.why);
    } else {
      use.why = without;
    }
    if (card != nullptr) {
      before = card->use();
      evaluator = card;
    } else if (way != Way::Formula && scene->faces != nullptr) {
      evaluator = std::make_shared<DesignEvaluator>(*scene, way == Way::Faces, threads);
    } else {
      evaluator = eval::make_reference_evaluator(scene->program, threads);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-get()_3]] - `calls` [INFERRED]
- [[Chosen]] - `method` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[Scene_28]] - `references` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]
- [[shared_ptr_36]] - `references` [EXTRACTED]
- [[use_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249