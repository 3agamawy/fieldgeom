---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 258"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# expect_distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:267)

```cpp
// Compares a solid with its exact distance, all around it and at every scale near the line from
// `a` to `b`, where it touches itself.
void expect_distance(const char* name, const FaceSet& set, Vec3 a, Vec3 b,
                     const std::function<double(Vec3)>& distance, std::mt19937_64& rng) {
  const int count = full_tier() ? 100000 : 4000;
  const fg::Box3 box = set.info().bounds;
  const Vec3 size = box.hi - box.lo;
  int failures = 0;
  int open = 0;
  int near_rays = 0;
  for (int i = 0; i < count; ++i) {
    Vec3 p{box.lo.x + size.x * between(rng, -0.5, 1.5), box.lo.y + size.y * between(rng, -0.5, 1.5),
           box.lo.z + size.z * between(rng, -0.5, 1.5)};
    const bool near = i % 2 == 0;
    if (near) {
      const double off = std::pow(10.0, between(rng, -6.0, 0.5));
      p = a + between(rng, -0.1, 1.1) * (b - a) + off * random_point(rng, 1.0);
    }
    const double truth = distance(p);
    const FaceSetSample s = set.eval(p);
    const bool contains = s.value.lo() <= truth + 1e-9 && s.value.hi() >= truth - 1e-9;
    if ((!s.lower_ok || !s.upper_ok || !contains) && ++failures <= 5) {
      ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): value ["
                    << s.value.lo() << ", " << s.value.hi() << "] " << s.lower_ok << s.upper_ok
                    << ", true " << truth;
    }
    const bool certain = s.value.lo() > 0.0 || s.value.hi() < 0.0;
    open += !certain && std::fabs(truth) > 1e-8 ? 1 : 0;
    near_rays += near && s.sign_by == fg::brep::SignBy::Rays ? 1 : 0;
  }
  EXPECT_EQ(failures, 0) << name;
  EXPECT_EQ(open, 0) << name;
  std::printf("[ measured ] %s: %d points, %d without a side, %d of %d near the line by rays\n",
              name, count, open, near_rays, count / 2);
}
```
<!-- context:end -->

## Connections
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[function_7]] - `references` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258