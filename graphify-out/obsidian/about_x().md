---
source_file: "tests/frames_test.cpp"
type: "code"
community: "Community 276"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_276
---

# about_x()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames_test.cpp]] · [tests/frames_test.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:26)

```cpp
Frame3 about_x(const Vec3& origin, double degrees) {
  const double a = degrees * 3.14159265358979323846 / 180.0;
  return {origin, {1, 0, 0}, {0.0, std::cos(a), std::sin(a)}, {0.0, -std::sin(a), std::cos(a)}};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[frames_test.cpp]] - `contains` [EXTRACTED]
- [[rig()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_276