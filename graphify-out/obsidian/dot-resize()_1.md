---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 184"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .resize()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::resize` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:69](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:69)

```text
    T* resize(std::size_t n) {
      if (n > room_) {
        run_->give_back(data_, room_ * sizeof(T));
        data_ = nullptr;
        room_ = 0;
        take(n, n);
      }
      return data_;
    }
```
<!-- context:end -->

## Connections
- [[dot-give_back()_1]] - `calls` [INFERRED]
- [[dot-take()_4]] - `calls` [EXTRACTED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184