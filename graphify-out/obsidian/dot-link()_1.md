---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L400"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .link()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:400](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:400)

```cpp
  void link(const Link& l) {
    if (!(l.arc.off < kInf)) {
      box(brick::kRedo, l.arc.box);
      return;
    }
    brick::CurveT<double> k{};
    k.flags = brick::kLoose | (l.past_start ? brick::kPastStart : 0U) |
              (l.past_end ? brick::kPastEnd : 0U);
    k.fat = l.fat;
    k.off = l.arc.off;
    k.v0 = flat(l.arc.from - mid_);
    k.v1 = flat(l.arc.to - mid_);
    if (l.arc.radius > 0.0) {
      k.kind = brick::kCircle;
      k.flags |= brick::kArcMinor;
      k.o = flat(l.arc.centre - mid_);
      k.z = flat(l.arc.axis);
      k.radius = l.arc.radius;
      k.n0 = flat(cross(l.arc.axis, unit(l.arc.from - l.arc.centre)));
      k.n1 = flat(cross(unit(l.arc.to - l.arc.centre), l.arc.axis));
    } else {
      k.kind = brick::kLine;
      k.o = k.v0;
      k.z = flat(unit(l.arc.to - l.arc.from));
      k.len = norm(l.arc.to - l.arc.from);
    }
    add(k, l.arc.box);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_11]] - `calls` [EXTRACTED]
- [[dot-box()]] - `calls` [EXTRACTED]
- [[dot-edge()_3]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Link_1]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[flat()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[unit()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157