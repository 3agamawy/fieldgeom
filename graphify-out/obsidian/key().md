---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:219](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:219)

```text
__device__ inline unsigned long long key(const Score& s) {
  return (static_cast<unsigned long long>(ordered(s.clearance)) << 32) | s.pose;
}
```
<!-- context:end -->

## Connections
- [[Score]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[keep_nearest()]] - `calls` [EXTRACTED]
- [[ordered()]] - `calls` [EXTRACTED]
- [[score_poses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104