---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L409"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .blank()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:409](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:409)

```cpp
  f::Edge blank(Vec3 at, f::EdgeKind kind, const Surface& a, const Surface& b) const {
    f::Edge e{};
    const double d[3] = {at.x - view_.centre[0], at.y - view_.centre[1], at.z - view_.centre[2]};
    for (int i = 0; i < 3; ++i) {
      e.at[i] = static_cast<float>(d[i]);
      e.rest[i] = static_cast<float>(d[i] - static_cast<double>(e.at[i]));
    }
    e.kind = kind;
    e.cos = kind == f::kSpace ? f::kNoEdge : f::kNoArc;
    e.step = a.step;
    e.face = a.face;
    e.other = b.step;
    return e;
  }
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[dot-line()_1]] - `calls` [EXTRACTED]
- [[dot-meet_somehow()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[Edge_14]] - `references` [EXTRACTED]
- [[EdgeKind]] - `references` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28