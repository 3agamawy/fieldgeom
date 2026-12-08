---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L307"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# keep_nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:307](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:307)

```text
// Keeps what the nearest pose of each run says, if it is one of these.
__global__ void keep_nearest(const Pose* poses, unsigned n, Board board, const Score* said) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n && said[i].pose != brep::brick::kNoPose &&
      board.best[poses[i].run] == key(said[i])) {
    board.nearest[poses[i].run] = said[i];
  }
}
```
<!-- context:end -->

## Connections
- [[Board]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[key()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104