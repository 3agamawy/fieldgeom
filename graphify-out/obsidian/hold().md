---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 322"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# hold()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:128)

```cpp
// Random points round the axis through (ax, ay), held against the closed form.
Held hold(const fg::compile::Program& program, double ax, double ay, double reach, double cx,
          double cy, double r, std::uint64_t seed) {
  Held h;
  const std::shared_ptr<const fg::compile::Program> design = as_design(cx, cy, r);
  EXPECT_NE(design, nullptr);
  if (design == nullptr) return h;
  std::mt19937_64 rng(seed);
  std::uniform_real_distribution<double> u(-1.0, 1.0);
  for (int i = 0; i < 4000; ++i) {
    const Vec3 p{ax + reach * u(rng), ay + reach * u(rng), 5.0 + 7.5 * u(rng)};
    if (p.x <= 0.5 || p.x >= kLength - 0.5 || p.y <= 0.5 || p.y >= kWidth - 0.5) continue;
    const double truth = plate_with_hole(p, cx, cy, r);
    const fg::eval::Detail d = fg::eval::evaluate(program, p);
    ++h.points;
    const double slack = 1e-9;
    if (truth < d.distance.lo() - slack || truth > d.distance.hi() + slack) ++h.outside_bound;
    const fg::eval::Detail same = fg::eval::evaluate(*design, p);
    if (same.distance.lo() > d.distance.hi() + slack ||
        same.distance.hi() < d.distance.lo() - slack) {
      ++h.against_design;
    }
    switch (d.sample.status) {
      case fg::eval::Status::Certified: {
        ++h.certified;
        const double off = std::abs(d.sample.value - truth);
        h.worst_certified = std::max(h.worst_certified, off);
        if (off > d.sample.error_bound + slack) ++h.certified_wrong;
        break;
      }
      case fg::eval::Status::BoundOnly:
        ++h.bound_only;
        break;
      case fg::eval::Status::Unknown:
        ++h.unknown;
        break;
    }
  }
  return h;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Held]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[as_design()]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[plate_with_hole()]] - `calls` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322