---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 28"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::take` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:79](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:79)

```text
    void take(std::size_t want, std::size_t need) {
      std::size_t bytes = want * sizeof(T);
      data_ = static_cast<T*>(run_->take(bytes, need * sizeof(T)));
      room_ = data_ == nullptr ? 0 : bytes / sizeof(T);
    }
```
<!-- context:end -->

## Connections
- [[dot-grow()_2]] - `calls` [EXTRACTED]
- [[dot-resize()_1]] - `calls` [EXTRACTED]
- [[dot-take()_4]] - `calls` [INFERRED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28