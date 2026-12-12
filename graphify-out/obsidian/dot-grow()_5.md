---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::grow` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:148](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:148)

```text
    // Keeps what is there. A large one grows where it is: to copy it would hold the old and the
    // new at once, and that was most of what building a large part took (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n <= room_ || !run_->ok()) {
        return data_;
      }
      if (range_.at != 0) {
        stretch(n);
        return data_;
      }
      T* old = data_;
      const std::size_t had = room_;
      if (n * sizeof(T) >= kLarge && run_->open(range_)) {
        data_ = reinterpret_cast<T*>(range_.at);
        stretch(n);
      } else {
        take(had == 0 ? n : std::max(n, had + had / 2), n);
      }
      if (old != nullptr && run_->ok()) {
        run_->check(cudaMemcpy(data_, old, had * sizeof(T), cudaMemcpyDeviceToDevice));
      }
      run_->give_back(old, had * sizeof(T));
      return data_;
    }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-give_back()_1]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-open()_1]] - `calls` [INFERRED]
- [[dot-stretch()_1]] - `calls` [EXTRACTED]
- [[dot-take()_5]] - `calls` [EXTRACTED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_68]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89