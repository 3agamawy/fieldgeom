---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# inverse_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames.cpp]] · [src/process/frames.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:28)

```cpp
// The map this frame -> its parent: the inverse of p -> (dot(p - origin, x), ...). The matrix M
// of that map has the axes as its rows, and they are perpendicular only as far as their numbers
// go. With E = I - M transpose(M), the inverse of M is transpose(M) (I + E + E^2 + ...), so no
// entry of it is farther from transpose(M) than the sum of that series allows.
bool inverse_of(const IAffine& down, const Vec3& origin, IAffine& up) {
  Interval product[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      product[i][j] =
          down.m[i][0] * down.m[j][0] + down.m[i][1] * down.m[j][1] + down.m[i][2] * down.m[j][2];
    }
  }
  const double e = off_identity(product);
  if (!(e < 0.5)) {
    return false;
  }
  double widest = 0.0;  // the largest sum of a row of |transpose(M)|
  for (int i = 0; i < 3; ++i) {
    const Interval row = abs(down.m[0][i]) + abs(down.m[1][i]) + abs(down.m[2][i]);
    widest = std::max(widest, row.hi());
  }
  const double slack = (Interval(widest) * Interval(e) / (Interval(1.0) - Interval(e))).hi();
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      up.m[i][j] = down.m[j][i] + Interval(-slack, slack);
    }
  }
  up.c = IVec3(origin);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[Framesadd()]] - `calls` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[off_identity()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78