---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L227"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .clear_around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:227](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:227)

```cpp
  // The same for a ball around w in which only some steps matter. Both faces have to.
  double clear_around(Vec3 w, std::uint32_t a, std::uint32_t b, double reach,
                      const f::Active& in) const {
    const double clear = clear_of(w, a, b, in);
    if (clear >= reach || view_.count > f::kMostActive) return clear;
    return both(active(w, reach, in), a, b) ? clear : reach;
  }
```
<!-- context:end -->

## Connections
- [[dot-active()]] - `calls` [EXTRACTED]
- [[dot-both()]] - `calls` [EXTRACTED]
- [[dot-clear_of()]] - `calls` [EXTRACTED]
- [[dot-meet_somehow()]] - `calls` [EXTRACTED]
- [[dot-walk()_1]] - `calls` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240