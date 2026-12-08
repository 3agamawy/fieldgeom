---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L266"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# unordered()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:266](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:266)

```text
__host__ __device__ inline float unordered(unsigned u) {
  u = (u >> 31) != 0U ? u & 0x7FFFFFFFU : ~u;
  float x;
  std::memcpy(&x, &u, 4);
  return x;
}
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131