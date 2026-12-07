---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .rounded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::rounded` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:170](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:170)

```text
  static std::size_t rounded(std::size_t bytes) {
    if (bytes > kKept) {
      return (bytes + 65535) / 65536 * 65536;
    }
    std::size_t n = 4096;
    while (n < bytes) {
      n *= 2;
    }
    return n;
  }
```
<!-- context:end -->

## Connections
- [[dot-give_back()]] - `calls` [EXTRACTED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190