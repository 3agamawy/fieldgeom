---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 184"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::grow` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:80](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:80)

```text
    // Keeps what is there. The old and the new are held at once while it is copied, so it grows
    // by an eighth more than it needs, not by half again (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n > room_) {
        T* old = data_;
        const std::size_t had = room_;
        take(had == 0 ? n : std::max(n, had + had / 8), n);
        if (old != nullptr && run_->ok()) {
          run_->check(cudaMemcpy(data_, old, had * sizeof(T), cudaMemcpyDeviceToDevice));
        }
        run_->give_back(old, had * sizeof(T));
      }
      return data_;
    }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-give_back()_1]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-take()_4]] - `calls` [EXTRACTED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184