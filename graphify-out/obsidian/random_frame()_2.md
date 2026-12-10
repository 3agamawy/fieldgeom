---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 330"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# random_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:234](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:234)

```cpp
// A random rotation as a frame: unit axes from a random unit quaternion, at a random origin.
inline Frame3 random_frame(std::mt19937_64& rng, double reach) {
  double q[4];
  double length = 0.0;
  do {
    for (double& c : q) {
      c = between(rng, -1.0, 1.0);
    }
    length = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
  } while (length < 0.1 || length > 1.0);
  const double w = q[0] / length;
  const double x = q[1] / length;
  const double y = q[2] / length;
  const double z = q[3] / length;
  return {random_point(rng, reach),
          {1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y)},
          {2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x)},
          {2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y)}};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[mt19937_64_10]] - `references` [EXTRACTED]
- [[random_part()]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330