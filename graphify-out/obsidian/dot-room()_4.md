---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L356"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .room()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::room` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:356](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:356)

```text
  std::size_t room() const { return live_ < limit_ ? limit_ - live_ : 0; }
```
<!-- context:end -->

## Connections
- [[dot-add()_18]] - `calls` [EXTRACTED]
- [[dot-evaluate()_2]] - `calls` [INFERRED]
- [[dot-stretch()_2]] - `calls` [EXTRACTED]
- [[dot-take()_6]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89