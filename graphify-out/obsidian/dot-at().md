---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 278"
location: "L60"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_278
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Curve::at` · in [[curves.h]] · [src/boundary/curves.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:60)

```cpp
  Vec3 at(double t) const;
```

Defined at [src/boundary/curves.cpp:573](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:573):

```cpp
Vec3 Curve::at(double t) const {
  if (kind == CurveKind::Line) return f.origin + t * f.x;
  if (kind != CurveKind::BSpline) {
    return f.origin + (a * std::cos(t)) * f.x + (b * std::sin(t)) * f.y;
  }
  const auto pieces = static_cast<double>(bezier.size() / 3);
  const double i = std::clamp(std::floor(t), 0.0, pieces - 1.0);
  const double u = t - i;
  const double v = 1.0 - u;
  const Vec3* const p = &bezier[3 * static_cast<std::size_t>(i)];
  return (v * v * v) * p[0] + (3.0 * u * v * v) * p[1] + (3.0 * u * u * v) * p[2] +
         (u * u * u) * p[3];
}
```
<!-- context:end -->

## Connections
- [[dot-keep()_1]] - `calls` [INFERRED]
- [[dot-leaving()]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[dot-stretches()]] - `calls` [INFERRED]
- [[Curve]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[crossings()]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[fit()]] - `calls` [INFERRED]
- [[followed()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_278