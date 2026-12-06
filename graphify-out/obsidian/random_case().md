---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# random_case()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:128)

```cpp
Case random_case(std::mt19937_64& rng, CurveKind kind) {
  const Frame3 f = random_frame(rng, 20.0);
  const double a = between(rng, 0.5, 15.0);
  const double b = between(rng, 0.5, 15.0);
  const double t0 = kind == CurveKind::Line ? between(rng, -20.0, 20.0) : between(rng, -kPi, kPi);
  double span = kind == CurveKind::Line ? between(rng, 0.1, 40.0) : between(rng, 0.05, 2.0 * kPi);
  if (kind != CurveKind::Line && rng() % 5 == 0) {
    span = 2.0 * kPi;
  }
  return {make_stretch(kind, f, a, b, t0, span), t0, span};
}
```
<!-- context:end -->

## Connections
- [[Case_2]] - `references` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[make_stretch()]] - `calls` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders