---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 236"
location: "L215"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
---

# hyperbola_ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:215](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:215)

```cpp
Ref hyperbola_ref(std::mt19937_64& rng) {
  Ref r;
  const Frame3 f = random_frame(rng, 20.0);
  const double a = between(rng, 0.5, 15.0);
  const double b = between(rng, 0.5, 15.0);
  const double u0 = between(rng, -2.0, 1.5);
  const double u1 = u0 + between(rng, 0.05, 2.5);
  r.what = "hyperbola";
  r.at = [=](double u) { return f.origin + (a * std::cosh(u)) * f.x + (b * std::sinh(u)) * f.y; };
  r.spans.emplace_back(u0, u1);
  const double s0 = std::tanh(0.5 * u0);
  const double s1 = std::tanh(0.5 * u1);
  r.to_ref = [=](std::size_t, double t) { return 2.0 * std::atanh(s0 + (s1 - s0) * t); };
  const char* why = fg::brep::add_hyperbola(f, a, b, s0, s1, r.pieces);
  EXPECT_EQ(why, nullptr) << (why != nullptr ? why : "");
  sample(r, 600);
  return r;
}
```
<!-- context:end -->

## Connections
- [[Ref]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]
- [[sample()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_236