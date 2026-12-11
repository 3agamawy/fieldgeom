---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L173"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .drop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::drop` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:173](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:173)

```text
    void drop() {
      if (range_.at != 0) {
        run_->close(range_);
      } else {
        run_->give_back(data_, room_ * sizeof(T));
      }
      data_ = nullptr;
      room_ = 0;
    }
```
<!-- context:end -->

## Connections
- [[dot-close()_1]] - `calls` [INFERRED]
- [[dot-give_back()_1]] - `calls` [INFERRED]
- [[dot-resize()_1]] - `calls` [EXTRACTED]
- [[dot-~Array()]] - `calls` [EXTRACTED]
- [[Array]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89