---
source_file: "tests/spline_test.cpp"
type: "code"
community: "B-spline Forms"
location: "L519"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-spline_Forms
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
- [[degree_1]] - `defines` [EXTRACTED]
- [[knots_1]] - `defines` [EXTRACTED]
- [[name_17]] - `defines` [EXTRACTED]
- [[points_5]] - `defines` [EXTRACTED]
- [[same_sense_2]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[t0_4]] - `defines` [EXTRACTED]
- [[t1_3]] - `defines` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]
- [[vector_43]] - `references` [EXTRACTED]
- [[weights_1]] - `defines` [EXTRACTED]
- [[written_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-spline_Forms