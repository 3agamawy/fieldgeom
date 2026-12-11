---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 127"
location: "L529"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_127
---

# Form

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:529](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:529)

```cpp
struct Form {
  const char* name;
  const char* written;
  bool same_sense;
  std::uint32_t degree;
  std::vector<Vec3> points;
  std::vector<double> weights;
  std::vector<double> knots;
  double t0, t1;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[degree]] - `defines` [EXTRACTED]
- [[knots]] - `defines` [EXTRACTED]
- [[name_9]] - `defines` [EXTRACTED]
- [[points_4]] - `defines` [EXTRACTED]
- [[same_sense]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[t0_1]] - `defines` [EXTRACTED]
- [[t1_1]] - `defines` [EXTRACTED]
- [[uint32_t_11]] - `references` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]
- [[weights]] - `defines` [EXTRACTED]
- [[written_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_127