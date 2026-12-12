---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# Picture

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:58)

```cpp
struct Picture {
  std::vector<std::uint8_t> label;
  std::vector<double> t;       // how far along the pixel's ray
  std::vector<double> stated;  // the surface is said to be no farther from the shown point
  explicit Picture(std::size_t pixels)
      : label(pixels, kNothing), t(pixels, 0.0), stated(pixels, 0.0) {}
};
```
<!-- context:end -->

## Connections
- [[dot-Picture()_1]] - `method` [EXTRACTED]
- [[drawn()]] - `references` [EXTRACTED]
- [[judged()]] - `references` [EXTRACTED]
- [[label_3]] - `defines` [EXTRACTED]
- [[stated_2]] - `defines` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[t_11]] - `defines` [EXTRACTED]
- [[uint8_t_17]] - `references` [EXTRACTED]
- [[vector_117]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374