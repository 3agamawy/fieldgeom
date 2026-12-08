---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L199"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# only()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:199](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:199)

```text
__device__ inline Placed only(const Solids& solids) {
  Placed one{};
  one.view = solids.alone;
  one.still = 1;
  return one;
}
```
<!-- context:end -->

## Connections
- [[Solids]] - `references` [EXTRACTED]
- [[ask()]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[score_poses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104