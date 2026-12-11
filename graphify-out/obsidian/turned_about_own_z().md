---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 293"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# turned_about_own_z()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:316](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:316)

```cpp
Frame3 turned_about_own_z(const Frame3& f, double angle) {
  const double c = std::cos(angle);
  const double s = std::sin(angle);
  return {f.origin, c * f.x + s * f.y, c * f.y - s * f.x, f.z};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[seams_elsewhere()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293