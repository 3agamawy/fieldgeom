---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L519"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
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
- [[name_16]] - `defines` [EXTRACTED]
- [[points_2]] - `defines` [EXTRACTED]
- [[same_sense_1]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[t0_2]] - `defines` [EXTRACTED]
- [[t1_2]] - `defines` [EXTRACTED]
- [[uint32_t_15]] - `references` [EXTRACTED]
- [[vector_29]] - `references` [EXTRACTED]
- [[weights]] - `defines` [EXTRACTED]
- [[written]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders