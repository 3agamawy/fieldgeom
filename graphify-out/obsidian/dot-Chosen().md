---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# .Chosen()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:61)

```cpp
  Chosen(GpuKeeper* keeper, const std::shared_ptr<const compile::Program>& program,
         unsigned threads, GpuUse& use) {
    if (keeper != nullptr) card = keeper->get(program, threads, use.why);
    if (card != nullptr) {
      before = card->use();
      evaluator = card;
    } else {
      evaluator = eval::make_reference_evaluator(program, threads);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [INFERRED]
- [[Chosen]] - `method` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[use_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159