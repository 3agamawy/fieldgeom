---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# stretch_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames.cpp]] · [src/process/frames.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:55)

```cpp
Interval stretch_of(const IAffine& a) {
  Interval product[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      product[i][j] = a.m[0][i] * a.m[0][j] + a.m[1][i] * a.m[1][j] + a.m[2][i] * a.m[2][j];
    }
  }
  const double e = std::min(off_identity(product), 1.0);
  return {sqrt(Interval(1.0) - Interval(e)).lo(), sqrt(Interval(1.0) + Interval(e)).hi()};
}
```
<!-- context:end -->

## Connections
- [[Framesbetween()]] - `calls` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[off_identity()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78