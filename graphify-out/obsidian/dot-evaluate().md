---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 48"
location: "L173"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_48
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::evaluate` · in [[engine.h]] · [include/fieldgeom/api/engine.h:173](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:173)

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
- [[TEST()_16]] - `calls` [INFERRED]
- [[compare()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_48