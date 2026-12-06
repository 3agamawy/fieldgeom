---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L140"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# expect_nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:140)

```cpp
void expect_nearest(const Case& c, const Vec3& p, double tightness, const char* what,
                    double point_width = 1e-9, bool one_nearest = true) {
  const Nearest got = nearest_on(c.st, p);
  const Brute want = brute_nearest(c.st, c.t0, c.span, p);
  const double slack = 1e-9 * (1.0 + want.distance);
  ASSERT_TRUE(got.distance.is_valid()) << what;
  EXPECT_LE(got.distance.lo(), want.distance + slack) << what;
  EXPECT_GE(got.distance.hi(), want.distance - slack) << what;
  EXPECT_LE(got.distance.hi() - got.distance.lo(), tightness) << what;
  // The point is on the stretch, and no farther away than the upper end says.
  const Vec3 q = got.point.mid();
  EXPECT_LE(norm(q - p), got.distance.hi() + slack) << what;
  EXPECT_LE(brute_nearest(c.st, c.t0, c.span, q).distance, std::max(1e-8, point_width)) << what;
  EXPECT_LE(rad(got.point), point_width) << what;
  // Where it lies. At an end the nearest point may sit a rounding step inside the stretch, and
  // then "inside" is the true answer. Where the curve clearly comes nearer beyond the end, the
  // end is the nearest point and nothing else may be claimed.
  ASSERT_NE(got.where, 0) << what;
  if (!one_nearest) {
    return;  // on an axis every point is as near, and rounding picks among them
  }
  const bool full = c.st.kind != CurveKind::Line && c.st.sweep == Sweep::Full;
  const double edge = 1e-6 * c.span;
  const auto beyond = [&](double t) { return norm(at(c.st, t) - p) < want.distance - 1e-6; };
  if (!full && want.t - c.t0 < edge) {
    EXPECT_TRUE(got.where & (kStart | kInside)) << what;
    if (beyond(c.t0 - 0.01 * c.span)) {
      EXPECT_EQ(got.where, kStart) << what;
    }
  } else if (!full && c.t0 + c.span - want.t < edge) {
    EXPECT_TRUE(got.where & (kEnd | kInside)) << what;
    if (beyond(c.t0 + 1.01 * c.span)) {
      EXPECT_EQ(got.where, kEnd) << what;
    }
  } else {
    EXPECT_TRUE(got.where & kInside) << what;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-is_valid()_1]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[Case_2]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at()_1]] - `calls` [EXTRACTED]
- [[brute_nearest()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[nearest_on()]] - `calls` [INFERRED]
- [[norm()]] - `calls` [INFERRED]
- [[rad()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Product_Readiness_and_Identity