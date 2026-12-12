---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# finish_placement()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:100)

```cpp
// Fills in how distances and points carry over. False when the map is too far from a rotation
// with a uniform scale for that to mean anything.
bool finish_placement(Placement& place) {
  if (place.identity) {
    return true;
  }
  const auto& m = place.to_local.m;
  Interval gram[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      gram[i][j] = m[0][i] * m[0][j] + m[1][i] * m[1][j] + m[2][i] * m[2][j];
    }
  }
  const double g = (gram[0][0].mid() + gram[1][1].mid() + gram[2][2].mid()) / 3.0;
  Interval off(0.0);
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      off += sqr(gram[i][j] - Interval(i == j ? g : 0.0));
    }
  }
  // Every singular value s of M has |s^2 - g| <= rho.
  const double rho = sqrt(off).hi();
  if (!(g > 0.0) || !(rho < 0.25 * g)) {
    return false;
  }
  place.g = g;
  place.stretch = Interval(1.0) / sqrt(Interval(detail::down(g - rho), detail::up(g + rho)));
  const Interval e = Interval(rho) / Interval(g);
  place.back = (e / (Interval(1.0) - e)).hi();
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[dot-sweep()]] - `calls` [EXTRACTED]
- [[Placement_3]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_27