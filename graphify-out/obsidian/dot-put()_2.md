---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::put` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:113](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:113)

```text
  template <class T>
  const T* put(Array<T>& to, const std::vector<T>& from) {
    T* at = to.resize(std::max<std::size_t>(1, from.size()));
    if (!from.empty() && ok()) {
      check(cudaMemcpy(at, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice));
    }
    return at;
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [EXTRACTED]
- [[dot-load()_1]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [INFERRED]
- [[Array]] - `references` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[vector_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190