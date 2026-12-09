---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 246"
location: "L177"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# live

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:177](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:177)

```cpp
  std::uint32_t child = kNone;                  // the first of eight
  std::uint32_t near = 0, near_count = 0;       // the elements that may reach into it
  bool live = false;                            // the surface may pass through it
```
<!-- context:end -->

## Connections
- [[Cell_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246