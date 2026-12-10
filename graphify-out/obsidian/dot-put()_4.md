---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L138"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_131
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::put` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:138](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:138)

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
- [[dot-designs()_1]] - `calls` [INFERRED]
- [[dot-keep()_2]] - `calls` [INFERRED]
- [[dot-load()_3]] - `calls` [INFERRED]
- [[dot-none_again()]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-patches()_1]] - `calls` [INFERRED]
- [[dot-ready()]] - `calls` [INFERRED]
- [[dot-score()_1]] - `calls` [INFERRED]
- [[dot-swap()_1]] - `calls` [INFERRED]
- [[Array]] - `references` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_131