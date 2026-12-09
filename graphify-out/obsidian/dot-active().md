---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L233"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .active()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:233](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:233)

```cpp
  f::Active active(Vec3 w, double reach, const f::Active& in) const {
    f::Plain value{};
    return f::active_in(view_, f::point(view_, w.x, w.y, w.z), static_cast<float>(1.001 * reach),
                        in, value);
  }
```
<!-- context:end -->

## Connections
- [[dot-clear_around()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-walk()_1]] - `calls` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240