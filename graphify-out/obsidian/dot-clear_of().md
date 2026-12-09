---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L212"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .clear_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:212](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:212)

```cpp
  // --------------------------------------------------------------- going along a curve
  // Nothing within this distance of w is on the faces of both steps and on the part. At most 0: w
  // may be. `in`: the steps that matter around there.
  double clear_of(Vec3 w, std::uint32_t a, std::uint32_t b, const f::Active& in) const {
    const f::Point p = f::point(view_, w.x, w.y, w.z);
    double most = 0.0;
    for (const std::uint32_t i : {a, b}) {
      const f::Step& l = formula_.steps[i];
      const f::V q = f::into(l, p);
      most = std::max(most,
                      static_cast<double>(f::abs_of(f::distance(l, q)) - 1.01F * f::off_at(l, q)));
    }
    if (most > 1e-2) return most;
    f::Plain s{};
    f::run(view_, p, in, s);
    return std::max(most, static_cast<double>(f::max_of(s.lo, -s.hi)));
  }
```
<!-- context:end -->

## Connections
- [[dot-clear_around()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240