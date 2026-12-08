---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 275"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_275
---

# .along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Curve::along` · in [[curves.h]] · [src/boundary/curves.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:61)

```cpp
  Vec3 along(double t) const;  // the derivative
```

Defined at [src/boundary/curves.cpp:587](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:587):

```cpp
Vec3 Curve::along(double t) const {
  if (kind == CurveKind::Line) return f.x;
  if (kind != CurveKind::BSpline) return (-a * std::sin(t)) * f.x + (b * std::cos(t)) * f.y;
  const auto pieces = static_cast<double>(bezier.size() / 3);
  const double i = std::clamp(std::floor(t), 0.0, pieces - 1.0);
  const double u = t - i;
  const double v = 1.0 - u;
  const Vec3* const p = &bezier[3 * static_cast<std::size_t>(i)];
  return (3.0 * v * v) * (p[1] - p[0]) + (6.0 * u * v) * (p[2] - p[1]) +
         (3.0 * u * u) * (p[3] - p[2]);
}
```
<!-- context:end -->

## Connections
- [[dot-stretch()]] - `calls` [INFERRED]
- [[Curve]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[crossings()]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_275