---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1007"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .score_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::score_of` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1007](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1007)

```text
  template <bool kAgain, bool kPatches>
  auto score_of(bool with) const {
    return with && places_ == 0 ? score_poses<kDesigns, kAgain, false>
           : with               ? score_poses<kSolidsAndDesigns, kAgain, kPatches>
           : alone_             ? score_poses<kAloneSolid, kAgain, kPatches>
                                : score_poses<kSolids, kAgain, kPatches>;
  }
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132