---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 396"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_396
---

# .cell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:154)

```cpp
  std::int64_t cell(double v) const { return static_cast<std::int64_t>(std::floor(v / side_)); }
```
<!-- context:end -->

## Connections
- [[dot-Grid()]] - `calls` [EXTRACTED]
- [[dot-reaches()]] - `calls` [EXTRACTED]
- [[Grid]] - `method` [EXTRACTED]
- [[int64_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_396