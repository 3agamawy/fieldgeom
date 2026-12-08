---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:31)

```text
inline double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-make()]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[time_point]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131