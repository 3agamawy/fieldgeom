---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L374"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .circle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:374](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:374)

```cpp
  void circle(Vec3 c, Vec3 n, double r, const Surface& a, const Surface& b) {
    if (!(r > 1e-9)) return;
    const Vec3 x = across(n);
    const Vec3 y = cross(n, x);
    const auto to = [&](double angle) { return std::cos(angle) * x + std::sin(angle) * y; };
    const double all = 2.0 * std::numbers::pi * r;
    std::vector<Piece> kept = walk([&](double s) { return c + r * to(s / r); }, all, a, b);
    if (kept.size() > 1 && kept.front().from <= 0.0 && kept.back().to >= all) {
      kept.front().from = kept.back().from - all;  // it goes on over the start
      kept.pop_back();
    }
    for (const Piece& p : kept) {
      f::Edge e = blank(c, f::kArc, a, b);
      e.radius = static_cast<float>(r);
      set(e.axis, n);
      const Vec3 u = to(0.5 * (p.from + p.to) / r);
      set(e.x, u);
      const double half = 0.5 * (p.to - p.from) / r + 1e-7;
      const bool full = half >= std::numbers::pi - 1e-6;
      e.cos = full ? f::kAllAround : static_cast<float>(std::cos(half));
      e.sin = full ? 0.0F : static_cast<float>(std::sin(half));
      const Vec3 in = corner(c + r * u, a, b);
      set(e.into, {dot(in, u), dot(in, n), 0.0});
      formula_.edges.push_back(e);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-across()]] - `calls` [EXTRACTED]
- [[dot-around()]] - `calls` [EXTRACTED]
- [[dot-blank()]] - `calls` [EXTRACTED]
- [[dot-corner()_1]] - `calls` [EXTRACTED]
- [[dot-meet_plane()]] - `calls` [EXTRACTED]
- [[dot-walk()_1]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28