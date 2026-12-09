---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 193"
location: "L213"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_193
---

# .room()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::room` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:213](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:213)

```text
  std::size_t room() const { return live_ < limit_ ? limit_ - live_ : 0; }
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [INFERRED]
- [[dot-take()_4]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_193