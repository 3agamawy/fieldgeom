---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::fail` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:148](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:148)

```text
  void fail(const std::string& why) {
    if (ok()) {
      why_ = why;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-stand()]] - `calls` [INFERRED]
- [[dot-take()_5]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131