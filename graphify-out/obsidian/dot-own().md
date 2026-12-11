---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .own()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:119)

```cpp
  std::uint32_t own(std::uint32_t t) const { return s_.patch[s_.triangles[3 * t]]; }
```
<!-- context:end -->

## Connections
- [[dot-label()_1]] - `calls` [EXTRACTED]
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[uint32_t_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145