---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1002"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .ask_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::ask_of` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1002](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1002)

```text
  // The pieces of the freeform faces.
  // The kernel for these solids. (Designs alone have no use for kPatches.)
  template <bool kAgain, bool kPatches>
  auto ask_of() const {
    return alone_ ? ask<true, kAgain, kPatches> : ask<false, kAgain, kPatches>;
  }
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132