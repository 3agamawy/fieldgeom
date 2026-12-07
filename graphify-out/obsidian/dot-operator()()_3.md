---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 223"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:29](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:29)

```text
  void operator()(cudaError_t e) {
    if (ok()) {
      first = e;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-ok()]] - `calls` [EXTRACTED]
- [[Check]] - `method` [EXTRACTED]
- [[cudaError_t]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223