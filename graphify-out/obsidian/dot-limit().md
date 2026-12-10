---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 184"
location: "L211"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .limit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::limit` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:211](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:211)

```text
  // What may be taken in all, what is taken now, and what is left of the limit.
  void limit(std::size_t bytes) { limit_ = bytes; }
```
<!-- context:end -->

## Connections
- [[dot-Engine()]] - `calls` [INFERRED]
- [[dot-evaluate()_2]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184