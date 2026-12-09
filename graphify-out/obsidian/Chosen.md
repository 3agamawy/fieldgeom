---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 196"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# Chosen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:137](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:137)

```cpp
// The evaluator for a job: on the graphics card if there is a keeper and the field can go there.
// Without a keeper, `without` says why.
struct Chosen {
  std::shared_ptr<eval::Evaluator> evaluator;
  std::shared_ptr<CardEvaluator> card;
  GpuUse before;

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
  // What was used since.
  void report(GpuUse& use) const {
    if (card == nullptr) return;
    use = card->use();
    use.preparing = before.points == 0 ? use.preparing : 0.0;
    use.points -= before.points;
    use.left -= before.left;
    use.left_by -= before.left_by;
    use.asking -= before.asking;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `method` [EXTRACTED]
- [[dot-report()_1]] - `method` [EXTRACTED]
- [[CardEvaluator]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[before_1]] - `defines` [EXTRACTED]
- [[card]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[evaluator_2]] - `defines` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196