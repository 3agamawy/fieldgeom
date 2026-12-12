---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 207"
location: "L435"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# megabytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:435](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:435)

```cpp
std::string megabytes(std::uint64_t bytes) {
  return std::to_string((bytes + (std::uint64_t{1} << 20) - 1) >> 20) + " MB";
}
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[string_54]] - `references` [EXTRACTED]
- [[uint64_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207