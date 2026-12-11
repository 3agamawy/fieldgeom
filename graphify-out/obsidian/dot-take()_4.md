---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::take` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:185](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:185)

```text
    void take(std::size_t want, std::size_t need) {
      std::size_t bytes = want * sizeof(T);
      data_ = static_cast<T*>(run_->take(bytes, need * sizeof(T)));
      room_ = data_ == nullptr ? 0 : bytes / sizeof(T);
    }
```
<!-- context:end -->

## Connections
- [[dot-grow()_5]] - `calls` [EXTRACTED]
- [[dot-resize()_1]] - `calls` [EXTRACTED]
- [[dot-take()_5]] - `calls` [INFERRED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89