---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 239"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# mutex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:38)

```cpp
  std::vector<std::uint32_t> leaf;  // of each place
  double slack = 0.0;               // what the gaps of the files add to every bound
  mutable std::mutex mutex;
```
<!-- context:end -->

## Connections
- [[impl_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239