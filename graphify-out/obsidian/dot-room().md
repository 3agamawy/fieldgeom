---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L392"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# .room()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:392](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:392)

```text
  template <class T>
  T* room(std::size_t n) {
    void* m = nullptr;
    bad = bad || cudaMalloc(&m, std::max<std::size_t>(n, 1) * sizeof(T)) != cudaSuccess;
    all.push_back(m);
    return static_cast<T*>(m);
  }
```
<!-- context:end -->

## Connections
- [[dot-copy()_1]] - `calls` [EXTRACTED]
- [[Memory_2]] - `method` [EXTRACTED]
- [[size_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286