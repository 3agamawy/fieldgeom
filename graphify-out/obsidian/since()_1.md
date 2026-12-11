---
source_file: "src/api/formula_evaluator.cpp"
type: "code"
community: "Community 200"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_evaluator.cpp]] · [src/api/formula_evaluator.cpp:19](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp:19)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[dot-create()_1]] - `calls` [EXTRACTED]
- [[dot-eval()]] - `calls` [EXTRACTED]
- [[formula_evaluator.cpp]] - `contains` [EXTRACTED]
- [[time_point_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200