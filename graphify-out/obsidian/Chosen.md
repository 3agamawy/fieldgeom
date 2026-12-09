---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 72"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_72
---

# Chosen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:110)

```cpp
// The evaluator for a job: on the graphics card if there is a keeper and the field can go there.
struct Chosen {
  std::shared_ptr<eval::Evaluator> evaluator;
  std::shared_ptr<CardEvaluator> card;
  GpuUse before;

  Chosen(GpuKeeper* keeper, const std::shared_ptr<const Scene>& scene, Way way, unsigned threads,
         GpuUse& use) {
    if (keeper != nullptr) card = keeper->get(scene, way, threads, use.why);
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
- [[GpuUse]] - `references` [EXTRACTED]
- [[before_4]] - `defines` [EXTRACTED]
- [[card_1]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[evaluator_2]] - `defines` [EXTRACTED]
- [[shared_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_72