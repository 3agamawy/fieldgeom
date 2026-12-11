---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:36)

```text
inline double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-make()_1]] - `calls` [EXTRACTED]
- [[dot-operator=()_5]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[time_point]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132