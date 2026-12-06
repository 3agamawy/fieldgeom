---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L387"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# expect_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:387](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:387)

```cpp
void expect_foot(const Surface& s, const SurfaceGeom& g, const Vec3& p, double tightness,
                 const char* what) {
  const Foot got = foot(g, p);
  // The cone of the model has two halves and the P1 distance measures to both. The kernel keeps
  // the half that widens along the axis, so the two agree only where that half is the nearer.
  const bool cone = g.kind == SurfaceKind::Cone;
  const bool other_half = cone && to_local(g.frame, p).z < -g.r / g.k;
  const double slack = 1e-9 * (1.0 + norm(p - g.frame.origin));
  ASSERT_TRUE(got.distance.is_valid()) << what;
  for (const double want : {cone ? cone_distance(g, p) : distance_to(s, p),
                            other_half ? cone_distance(g, p) : distance_to(s, p)}) {
    EXPECT_LE(got.distance.lo(), want + slack) << what;
    EXPECT_GE(got.distance.hi(), want - slack) << what;
  }
  EXPECT_LE(got.distance.hi() - got.distance.lo(), tightness) << what;
  const Vec3 q = got.point.mid();
  EXPECT_LE(std::fabs(implicit(g, q)), 1e-9) << what;
  EXPECT_LE(norm(q - p), got.distance.hi() + slack) << what;
  EXPECT_GE(norm(q - p), got.distance.lo() - slack) << what;
  // The side agrees with the implicit function wherever it is decided.
  const double f = implicit(g, p);
  if (got.side.lo() > 0.0) {
    EXPECT_GT(f, -slack) << what;
  }
  if (got.side.hi() < 0.0) {
    EXPECT_LT(f, slack) << what;
  }
  EXPECT_LE(std::fabs(std::fabs(got.side.mid()) - got.distance.mid()), tightness + slack) << what;
  // The normal has length one, and away from the apex the point is p moved back along it.
  const Vec3 n = got.normal.mid();
  EXPECT_NEAR(norm(n), 1.0, 1e-9) << what;
  if (!got.apex && tightness <= 1e-9) {
    EXPECT_LE(norm(q + got.side.mid() * n - p), 1e-8 * (1.0 + got.distance.mid())) << what;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-is_valid()_1]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Surface_6]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cone_distance()]] - `calls` [EXTRACTED]
- [[distance_to()]] - `calls` [INFERRED]
- [[implicit()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers