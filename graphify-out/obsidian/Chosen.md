---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# Chosen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:56)

```cpp
// The evaluator for a job: on the graphics card if there is a keeper and the field can go there.
struct Chosen {
  std::shared_ptr<eval::Evaluator> evaluator;
  std::shared_ptr<GpuEvaluator> card;
  GpuUse before;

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
  // What was used since.
  void report(GpuUse& use) const {
    if (card == nullptr) return;
    use = card->use();
    use.preparing = before.points == 0 ? use.preparing : 0.0;
    use.points -= before.points;
    use.left -= before.left;
    use.asking -= before.asking;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `method` [EXTRACTED]
- [[dot-report()_3]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[GpuUse]] - `references` [EXTRACTED]
- [[before]] - `defines` [EXTRACTED]
- [[card_1]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[evaluator_1]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159