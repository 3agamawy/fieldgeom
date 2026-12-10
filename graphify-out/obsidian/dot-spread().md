---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .spread()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:183](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:183)

```cpp
  // Steps of this many, round and round, reach each of `n` places once, all over them from the
  // start on.
  static std::size_t spread(std::size_t n) {
    std::size_t stride =
        std::max<std::size_t>(1, static_cast<std::size_t>(0.6180339887 * static_cast<double>(n)));
    while (std::gcd(stride, n) > 1) ++stride;
    return stride;
  }
```
<!-- context:end -->

## Connections
- [[dot-ask()]] - `calls` [EXTRACTED]
- [[Field]] - `method` [EXTRACTED]
- [[size_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263