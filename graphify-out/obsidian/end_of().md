---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L254"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# end_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:254](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:254)

```cpp
// The line at which the piece ends, from the field's answer just beyond it. Between the line and
// that place the field in the plane of the disc is taken to be straight, which it is where the
// other face is flat or the edge is straight. False: the two faces meet smoothly, or the line
// lies outside the disc: no end.
bool end_of(const Witness& w, const Vec3& normal, const Finder& f, End& out) {
  const Vec3 g = unit(f.got.gradient);
  const Vec3 flat = g - dot(g, normal) * normal;  // the part of the gradient in the plane
  const double slope = norm(flat);
  if (!(slope > kSmooth)) return false;
  // The field grows along `flat`. Where it would be zero in the plane is the line.
  Vec3 along = flat / slope;
  double share = dot(f.way, along);
  // A way that runs along the line cannot say on which side of it the piece lies. Another way,
  // across the line, finds the same end and can.
  if (std::abs(share) <= 0.2) return false;
  double at = f.hi * share - f.got.value / slope;
  // The line is looked at from the piece: `along` points to what lies beyond it, as the way that
  // was searched does.
  if (share < 0.0) {
    along = -along;
    share = -share;
    at = -at;
  }
  // On the way that was searched the end lies between lo and hi.
  const double met = at / share;
  const double slack = f.hi - f.lo;
  if (met < f.lo - slack || met > f.hi + slack) at = 0.5 * (f.lo + f.hi) * share;
  if (!(at < w.footprint)) return false;
  out.along = along;
  out.at = std::max(at, 1e-9 * w.footprint);
  return true;
}
```
<!-- context:end -->

## Connections
- [[End]] - `references` [EXTRACTED]
- [[Finder_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness_4]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[unit()_6]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246