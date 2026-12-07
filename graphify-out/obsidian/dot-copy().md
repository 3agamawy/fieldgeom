---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:99](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:99)

```text
  template <class T>
  static void copy(Check& check, T*& to, const std::vector<T>& from) {
    const std::size_t bytes = std::max<std::size_t>(1, from.size()) * sizeof(T);
    check(cudaMalloc(&to, bytes));
    if (check.ok() && !from.empty()) {
      check(cudaMemcpy(to, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-load()_1]] - `calls` [EXTRACTED]
- [[Check]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190