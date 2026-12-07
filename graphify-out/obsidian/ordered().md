---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L209"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# ordered()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:209](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:209)

```text
// Numbers in the order of the floats.
__host__ __device__ inline unsigned ordered(float x) {
  const unsigned u = brep::brick::word(&x);
  return (u >> 31) != 0U ? ~u : u | 0x80000000U;
}
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[key()]] - `calls` [EXTRACTED]
- [[score_poses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104