---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 9"
location: "L324"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_9
---

# frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:324](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:324)

```cpp
fg::Frame3 frame(const Group::One& o) {
  fg::Frame3 f;
  f.origin = o.at;
  const double angle = norm(o.turn);
  if (angle > 0.0) {
    const Vec3 k = o.turn / angle;
    const auto turned = [&](Vec3 v) {
      return std::cos(angle) * v + std::sin(angle) * cross(k, v) +
             ((1.0 - std::cos(angle)) * dot(k, v)) * k;
    };
    f.x = turned({1.0, 0.0, 0.0});
    f.z = turned({0.0, 0.0, 1.0});
    f.y = cross(f.z, f.x);
  }
  return f;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[One]] - `references` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[dot()_4]] - `calls` [INFERRED]
- [[norm()_4]] - `calls` [INFERRED]
- [[stand()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_9