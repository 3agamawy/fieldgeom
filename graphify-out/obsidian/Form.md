---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 130"
location: "L519"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_130
---

# Form

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:519](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:519)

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
- [[name_11]] - `defines` [EXTRACTED]
- [[points_1]] - `defines` [EXTRACTED]
- [[same_sense_1]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[t0]] - `defines` [EXTRACTED]
- [[t1]] - `defines` [EXTRACTED]
- [[uint32_t_8]] - `references` [EXTRACTED]
- [[vector_12]] - `references` [EXTRACTED]
- [[weights]] - `defines` [EXTRACTED]
- [[written]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_130