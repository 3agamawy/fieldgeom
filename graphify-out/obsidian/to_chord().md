---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 320"
location: "L307"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# to_chord()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:307](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:307)

```cpp
double to_chord(const Vec3& a, const Vec3& b, const Vec3& p) {
  const Vec3 d = b - a;
  const double t = std::clamp(dot(p - a, d) / std::max(dot(d, d), 1e-300), 0.0, 1.0);
  return norm(p - a - t * d);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320