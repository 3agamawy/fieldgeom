---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .both()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:238](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:238)

```cpp
  static bool both(const f::Active& in, std::uint32_t a, std::uint32_t b) {
    return ((in.run >> a) & (in.run >> b) & 1U) != 0U;
  }
```
<!-- context:end -->

## Connections
- [[dot-clear_around()]] - `calls` [EXTRACTED]
- [[dot-walk()_1]] - `calls` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240