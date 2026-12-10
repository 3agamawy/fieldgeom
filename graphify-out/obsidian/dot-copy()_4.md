---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::copy` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:126](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:126)

```text
  template <class T>
  std::vector<T> copy(const T* at, std::size_t n) {
    std::vector<T> out(n);
    if (n != 0 && ok()) {
      check(cudaMemcpy(out.data(), at, n * sizeof(T), cudaMemcpyDeviceToHost));
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [EXTRACTED]
- [[dot-copy()_3]] - `calls` [INFERRED]
- [[dot-data()_2]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-read()_4]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_54]] - `references` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131