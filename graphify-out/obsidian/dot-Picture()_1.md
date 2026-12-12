---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# .Picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:62)

```cpp
  std::vector<double> t;       // how far along the pixel's ray
  std::vector<double> stated;  // the surface is said to be no farther from the shown point
  explicit Picture(std::size_t pixels)
      : label(pixels, kNothing), t(pixels, 0.0), stated(pixels, 0.0) {}
```
<!-- context:end -->

## Connections
- [[Picture]] - `method` [EXTRACTED]
- [[size_t_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374