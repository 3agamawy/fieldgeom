---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Parameter Value Kinds"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parameter_Value_Kinds
---

# compare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:97)

```cpp
// At every point the two programs describe the same solid: the signs agree wherever both are
// sure, and two certified distances agree within their bounds.
Tally compare(const Pair& pair, const std::vector<Vec3>& points, const std::string& label) {
  Tally t;
  for (const Vec3& p : points) {
    const Detail a = fg::eval::evaluate(*pair.solid, p);
    const Detail b = fg::eval::evaluate(*pair.twin, p);
    ++t.points;
    const auto fail = [&](const char* what) {
      if (++t.failures <= 5) {
        ADD_FAILURE() << label << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
                      << "): solid " << a.sample.value << " +- " << a.sample.error_bound << " ("
                      << to_string(a.sample.status) << "), twin " << b.sample.value << " +- "
                      << b.sample.error_bound << " (" << to_string(b.sample.status) << ")";
      }
    };
    const bool sure_a = a.sample.status != Status::Unknown &&
                        std::fabs(a.sample.value) > a.sample.error_bound + 1e-9;
    const bool sure_b = b.sample.status != Status::Unknown &&
                        std::fabs(b.sample.value) > b.sample.error_bound + 1e-9;
    if (sure_a && sure_b && (a.sample.value > 0.0) != (b.sample.value > 0.0)) {
      fail("the signs differ");
    }
    if (a.sample.status == Status::Certified) {
      ++t.certified;
      t.widest = std::max(t.widest, a.sample.error_bound);
      if (!std::isfinite(a.sample.error_bound)) {
        fail("certified without a bound");
      }
    }
    if (b.sample.status == Status::Certified) {
      ++t.twin_certified;
    }
    if (a.sample.status == Status::Certified && b.sample.status == Status::Certified &&
        std::fabs(a.sample.value - b.sample.value) >
            a.sample.error_bound + b.sample.error_bound + 1e-9) {
      fail("two certified distances differ");
    }
    // A bound-only result never claims more distance than there is.
    if (a.sample.status == Status::BoundOnly && b.sample.status == Status::Certified &&
        std::fabs(a.sample.value) - a.sample.error_bound >
            std::fabs(b.sample.value) + b.sample.error_bound + 1e-9) {
      fail("a bound claims more distance than there is");
    }
  }
  EXPECT_EQ(t.failures, 0) << label;
  return t;
}
```
<!-- context:end -->

## Connections
- [[Pair]] - `references` [EXTRACTED]
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[Tally]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]
- [[to_string()_2]] - `calls` [INFERRED]
- [[vector_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parameter_Value_Kinds