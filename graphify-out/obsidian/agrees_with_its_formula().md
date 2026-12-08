---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 22"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# agrees_with_its_formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:127)

```cpp
// The formula knows the side of every point and never gives too large a distance. Where it can
// certify its distance, the table has the same. `by_edges`: the share of the points, half of them
// close to the surface, where float32 with the edges is exact.
void agrees_with_its_formula(const std::string& name, const fg::compile::Program& formula,
                             const fg::boundary::Table& t, double by_edges = 0.985) {
  ASSERT_NE(t.program, nullptr) << name << ": " << t.why;
  const fg::brep::FaceSetInfo& info = t.solid->info();
  EXPECT_TRUE(info.closed) << name;
  EXPECT_EQ(info.exact, info.faces) << name;
  EXPECT_FALSE(info.inside_out) << name;
  EXPECT_LE(info.tolerance, 2e-6) << name;
  std::size_t wrong = 0;
  std::size_t exact_before = 0;
  Quick quick(formula);
  std::size_t exact = 0;
  const std::vector<Vec3> points = points_around(t, fg::test::full_tier() ? 100000 : 6000);
  for (const Vec3& p : points) {
    const fg::eval::Detail f = fg::eval::evaluate(formula, p);
    const fg::eval::Sample s = fg::eval::evaluate(*t.program, p).sample;
    quick.ask(name, p, s);
    const double allowed = s.error_bound + f.field.rad() + 1e-9;
    const bool side = std::fabs(s.value) <= allowed || (s.value < 0.0) == (f.field.mid() < 0.0);
    const bool bound = std::fabs(f.field.mid()) <= std::fabs(s.value) + allowed;
    const bool same = f.sample.status != Status::Certified ||
                      std::fabs(f.sample.value - s.value) <= allowed + f.sample.error_bound;
    if (!(side && bound && same) && ++wrong <= 3) {
      ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): the formula "
                    << f.sample.value << " (" << to_string(f.sample.status) << "), the table "
                    << s.value << " +- " << s.error_bound;
    }
    exact_before += f.sample.status == Status::Certified ? 1 : 0;
    exact += s.status == Status::Certified && s.error_bound <= 1e-3 ? 1 : 0;
  }
  EXPECT_EQ(wrong, 0U) << name;
  EXPECT_GE(static_cast<double>(exact), 0.99 * static_cast<double>(points.size())) << name;
  std::cout << "[ measured ] " << name << ": " << info.faces << " faces, " << t.model->edges.size()
            << " edges, " << t.model->vertices.size() << " corners in " << 1e3 * t.seconds
            << " ms; exact at " << exact << " of " << points.size() << " points, before at "
            << exact_before << "\n[ measured ]   the formula in float32: exact at " << quick.exact
            << ", only the side at " << quick.side << ", with the edges exact at "
            << quick.exact_by_edges << ", largest bound " << quick.most << " mm\n";
  EXPECT_EQ(quick.wrong, 0U) << name;
  EXPECT_EQ(quick.other_bits, 0U) << name;
  EXPECT_GE(static_cast<double>(quick.exact_by_edges), by_edges * static_cast<double>(quick.asked))
      << name;
  EXPECT_LE(quick.most, 2e-3) << name;
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[points_around()_1]] - `calls` [EXTRACTED]
- [[string_49]] - `references` [EXTRACTED]
- [[to_string()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_22