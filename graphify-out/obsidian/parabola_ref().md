---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 258"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# parabola_ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:234](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:234)

```cpp
Ref parabola_ref(std::mt19937_64& rng) {
  Ref r;
  const Frame3 f = random_frame(rng, 20.0);
  const double focal = between(rng, 0.2, 10.0);
  const double u0 = between(rng, -3.0, 2.5);
  const double u1 = u0 + between(rng, 0.05, 3.5);
  r.what = "parabola";
  r.at = [=](double u) { return f.origin + (focal * u * u) * f.x + (2.0 * focal * u) * f.y; };
  r.spans.emplace_back(u0, u1);
  r.to_ref = [=](std::size_t, double t) { return u0 + (u1 - u0) * t; };
  const char* why = fg::brep::add_parabola(f, focal, u0, u1, r.pieces);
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

#graphify/code #graphify/EXTRACTED #community/Community_258