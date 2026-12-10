---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 219"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# Ref

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:102](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:102)

```cpp
// One stretch of a curve: by its definition, and as the kernel's pieces.
struct Ref {
  std::string what;
  std::function<Vec3(double)> at;                // the curve by its definition
  std::vector<std::pair<double, double>> spans;  // its smooth parts, in the definition's parameter
  // Where the kernel's piece i, at its own parameter 0 to 1, is in the definition's parameter.
  std::function<double(std::size_t, double)> to_ref;
  PieceCurve pieces;
  // Dense samples, in order. Every smooth part has its own, from its start to its end, so the
  // place where two parts meet is there twice.
  std::vector<double> ts;
  std::vector<Vec3> pts;
  std::vector<std::size_t> first;  // where the samples of each smooth part start, and the end
  double size = 1.0;               // roughly how far the stretch reaches
};
```
<!-- context:end -->

## Connections
- [[PieceCurve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_19]] - `defines` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[brute_nearest()_1]] - `references` [EXTRACTED]
- [[curve()_1]] - `references` [EXTRACTED]
- [[first_5]] - `defines` [EXTRACTED]
- [[function_3]] - `references` [EXTRACTED]
- [[hyperbola_ref()]] - `references` [EXTRACTED]
- [[pair_4]] - `references` [EXTRACTED]
- [[parabola_ref()]] - `references` [EXTRACTED]
- [[pieces_2]] - `defines` [EXTRACTED]
- [[pts]] - `defines` [EXTRACTED]
- [[query_point()]] - `references` [EXTRACTED]
- [[sample()]] - `references` [EXTRACTED]
- [[size_5]] - `defines` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]
- [[spans]] - `defines` [EXTRACTED]
- [[spline_ref()]] - `references` [EXTRACTED]
- [[string_47]] - `references` [EXTRACTED]
- [[to_ref]] - `defines` [EXTRACTED]
- [[ts]] - `defines` [EXTRACTED]
- [[vector_48]] - `references` [EXTRACTED]
- [[what_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219