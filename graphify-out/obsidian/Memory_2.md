---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 308"
location: "L382"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_308
---

# Memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:382](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:382)

```text
struct Memory {
  std::vector<void*> all;
  bool bad = false;

  ~Memory() {
    for (void* m : all) {
      cudaFree(m);
    }
  }
  template <class T>
  T* room(std::size_t n) {
    void* m = nullptr;
    bad = bad || cudaMalloc(&m, std::max<std::size_t>(n, 1) * sizeof(T)) != cudaSuccess;
    all.push_back(m);
    return static_cast<T*>(m);
  }
  template <class T>
  const T* copy(const std::vector<T>& from) {
    T* to = room<T>(from.size());
    if (!bad && !from.empty()) {
      bad = cudaMemcpy(to, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice) !=
            cudaSuccess;
    }
    return to;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-copy()_1]] - `method` [EXTRACTED]
- [[dot-room()]] - `method` [EXTRACTED]
- [[dot-~Memory()]] - `method` [EXTRACTED]
- [[all_2]] - `defines` [EXTRACTED]
- [[bad]] - `defines` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[vector_76]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_308