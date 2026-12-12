---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L357"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .line()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:357](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:357)

```cpp
  void line(Vec3 c, Vec3 n, const Surface& a, const Surface& b) {
    // Only where it can be in the box of the part.
    c = c + dot(middle_ - c, n) * n;
    const double off = norm(middle_ - c);
    const double reach = 0.5 * size_ + 1e-3;
    if (off >= reach) return;
    const double half = std::sqrt(reach * reach - off * off);
    const Vec3 start = c - half * n;
    for (const Piece& p : walk([&](double s) { return start + s * n; }, 2.0 * half, a, b)) {
      f::Edge e = blank(start + 0.5 * (p.from + p.to) * n, f::kLine, a, b);
      e.radius = static_cast<float>(0.5 * (p.to - p.from) * (1.0 + 1e-7) + 1e-7);
      set(e.axis, n);
      const Vec3 m = start + 0.5 * (p.from + p.to) * n;
      set(e.into, corner(m, a, b));
      formula_.edges.push_back(e);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-blank()]] - `calls` [EXTRACTED]
- [[dot-corner()_1]] - `calls` [EXTRACTED]
- [[dot-meet_plane()]] - `calls` [EXTRACTED]
- [[dot-meet_turned()]] - `calls` [EXTRACTED]
- [[dot-walk()_1]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28