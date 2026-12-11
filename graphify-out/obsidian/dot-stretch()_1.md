---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L181"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::stretch` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:181](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:181)

```text
    void stretch(std::size_t n) {
      run_->stretch(range_, n * sizeof(T));
      room_ = range_.bytes / sizeof(T);
    }
```
<!-- context:end -->

## Connections
- [[dot-grow()_5]] - `calls` [EXTRACTED]
- [[dot-stretch()_2]] - `calls` [INFERRED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89