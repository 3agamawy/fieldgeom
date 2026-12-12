---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 445"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_445
---

# std::uint8_t

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:57)

```cpp
// What a path shows, pixel by pixel.
enum : std::uint8_t { kNothing = 0, kShown = 1, kNotProven = 2, kNoClaim = 3 };
```
<!-- context:end -->

## Connections
- [[kNoClaim]] - `case_of` [EXTRACTED]
- [[kNotProven]] - `case_of` [EXTRACTED]
- [[kNothing_2]] - `case_of` [EXTRACTED]
- [[kShown]] - `case_of` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_445