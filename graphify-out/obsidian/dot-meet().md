---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L508"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .meet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:508](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:508)

```cpp
  // ------------------------------------------------------------------------- where two faces meet
  // False: they may meet in a curve that is no line and no circle.
  bool meet(const Surface& a, const Surface& b) {
    if (a.kind > b.kind) return meet(b, a);
    if (a.kind == Surface::kPlane) return meet_plane(a, b);
    if (a.kind == Surface::kBall && b.kind == Surface::kBall) {
      const Vec3 d = b.c - a.c;
      const double far = norm(d);
      if (far > kTouch) around(a.c, (1.0 / far) * d, a, b);
      return true;
    }
    if (a.kind == Surface::kBall) return meet_turned(b, a);
    return meet_turned(a, b);
  }
```
<!-- context:end -->

## Connections
- [[dot-around()]] - `calls` [EXTRACTED]
- [[dot-meet()]] - `calls` [EXTRACTED]
- [[dot-meet_plane()]] - `calls` [EXTRACTED]
- [[dot-meet_turned()]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28