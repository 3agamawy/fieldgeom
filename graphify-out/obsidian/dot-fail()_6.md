---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 28"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::fail` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:123](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:123)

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
- [[OnCard]] - `method` [EXTRACTED]
- [[string_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28