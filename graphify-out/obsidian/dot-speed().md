---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 20"
location: "L62"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_20
---

# .speed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Curve::speed` · in [[curves.h]] · [src/boundary/curves.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:62)

```cpp
  Vec3 along(double t) const;  // the derivative
  double speed() const;        // the length of the derivative is at most this
```

Defined at [src/boundary/curves.cpp:599](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:599):

```cpp
double Curve::speed() const {
  if (kind == CurveKind::Line) return 1.0;
  if (kind != CurveKind::BSpline) return std::max(a, b);
  double most = 0.0;
  for (std::size_t i = 1; i < bezier.size(); ++i) {
    most = std::max(most, 3.0 * norm(bezier[i] - bezier[i - 1]));
  }
  return most;
}
```
<!-- context:end -->

## Connections
- [[dot-leaving()]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[dot-stretches()]] - `calls` [INFERRED]
- [[Curve]] - `method` [EXTRACTED]
- [[crossings()]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_20