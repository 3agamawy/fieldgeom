---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L622"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# .in_pieces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::in_pieces` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:622](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:622)

```text
  // Runs `go` over the list, in pieces that are short enough for Windows.
  template <class Go>
  void in_pieces(const Again& again, unsigned piece, const Go& go) {
    const unsigned n = run_.read(again.count);
    for (unsigned from = 0; from < n && run_.ok(); from += piece) {
      go(from, std::min(piece, n - from));
      run_.check(cudaGetLastError());
      run_.check(cudaDeviceSynchronize());
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-read()_4]] - `calls` [INFERRED]
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[Again]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104