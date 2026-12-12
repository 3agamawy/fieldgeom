---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L12"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# off_identity()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames.cpp]] · [src/process/frames.cpp:12](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:12)

```cpp
// The largest sum of a row of |a - identity|, rounded up.
double off_identity(const Interval a[3][3]) {
  double worst = 0.0;
  for (int i = 0; i < 3; ++i) {
    Interval row(0.0);
    for (int j = 0; j < 3; ++j) {
      row = row + abs(a[i][j] - Interval(i == j ? 1.0 : 0.0));
    }
    worst = std::max(worst, row.hi());
  }
  return worst;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[inverse_of()]] - `calls` [EXTRACTED]
- [[stretch_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78