---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 25"
location: "L977"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# crossings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:977](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:977)

```cpp
void crossings(const PieceCurve& c, const IVec3& a, const IVec3& m, std::vector<Crossing>& out) {
  out.clear();
  thread_local std::vector<Zero> zeros;
  const auto count = static_cast<std::uint32_t>(c.pieces.size());
  for (std::uint32_t index = 0; index < count; ++index) {
    const Piece& piece = c.pieces[index];
    // A piece whose box is clear of the plane does not meet it.
    const Interval side = dot(IVec3(piece.box) - a, m);
    if (side.lo() > 0.0 || side.hi() < 0.0) {
      continue;
    }
    // The height above the plane, times the weight, is a polynomial of the piece's degree.
    const int n = static_cast<int>(piece.degree);
    Interval height[kTop + 1];
    for (int j = 0; j <= n; ++j) {
      const IVec3& x = c.xyz[piece.first + static_cast<std::uint32_t>(j)];
      const Interval& w = c.w[piece.first + static_cast<std::uint32_t>(j)];
      height[j] = dot(piece.rational ? x - w * a : x - a, m);
    }
    isolate(height, n, zeros);
    for (const Zero& z : zeros) {
      out.push_back({point_at(c, index, Interval(z.lo, z.hi)), z.simple, index});
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Crossing_3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[TEST()_8]] - `calls` [INFERRED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[cross_pieces()]] - `calls` [INFERRED]
- [[dot()_3]] - `calls` [INFERRED]
- [[isolate()]] - `calls` [EXTRACTED]
- [[point_at()_1]] - `calls` [EXTRACTED]
- [[vector_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25