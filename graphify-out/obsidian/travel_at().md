---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 28"
location: "L834"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# travel_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:834](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:834)

```cpp
// At an end a piece runs towards its next control point, and when that one is in the same
// place, towards the one after.
Vec3 travel_at(const PieceCurve& c, bool at_end) {
  if (c.pieces.empty()) {
    return {};
  }
  const Piece& piece = at_end ? c.pieces.back() : c.pieces.front();
  const auto point = [&](std::uint32_t j) {
    return divide(c.xyz[piece.first + j], c.w[piece.first + j]).mid();
  };
  const Vec3 size = piece.box.hi - piece.box.lo;
  const double least = 1e-9 * (norm(size) + std::numeric_limits<double>::min());
  const Vec3 corner = point(at_end ? piece.degree : 0);
  for (std::uint32_t j = 1; j <= piece.degree; ++j) {
    const Vec3 other = point(at_end ? piece.degree - j : j);
    const Vec3 way = at_end ? corner - other : other - corner;
    if (const double len = norm(way); len > least && std::isfinite(len)) {
      return way / len;
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[PieceCurve]] - `references` [EXTRACTED]
- [[TEST()_19]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[corners_of()]] - `calls` [INFERRED]
- [[divide()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[travel()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28