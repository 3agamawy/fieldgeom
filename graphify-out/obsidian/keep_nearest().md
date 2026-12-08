---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L324"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# keep_nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:324](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:324)

```text
// Keeps what the nearest pose of each run says, if it is one of these.
__global__ void keep_nearest(Poses poses, unsigned base, unsigned n, Board board, const Score* said) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n && said[i].pose != brep::brick::kNoPose) {
    const unsigned run = poses[base + i].run;
    if (board.best[run] == key(said[i])) {
      board.nearest[run] = said[i];
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Board]] - `references` [EXTRACTED]
- [[Poses_1]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[key()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104