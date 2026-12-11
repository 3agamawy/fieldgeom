---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 197"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::evaluate` · in [[engine.h]] · [include/fieldgeom/api/engine.h:237](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:237)

```cpp
  // Starts evaluating the points on the scene's field and returns at once. The answers are those
  // of the reference evaluator, whatever the number of threads, unless options.within_mm allows
  // the graphics card.
  std::unique_ptr<EvalJob> evaluate(std::shared_ptr<const Scene> scene, std::vector<Vec3> points,
                                    const eval::EvalOptions& options = {});
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[expect_bricks()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_197