---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 308"
location: "L399"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_308
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:399](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:399)

```text
  template <class T>
  const T* copy(const std::vector<T>& from) {
    T* to = room<T>(from.size());
    if (!bad && !from.empty()) {
      bad = cudaMemcpy(to, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice) !=
            cudaSuccess;
    }
    return to;
  }
```
<!-- context:end -->

## Connections
- [[dot-room()]] - `calls` [EXTRACTED]
- [[Memory_2]] - `method` [EXTRACTED]
- [[search()]] - `calls` [EXTRACTED]
- [[vector_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_308