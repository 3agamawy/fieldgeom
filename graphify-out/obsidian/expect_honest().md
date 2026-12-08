---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 74"
location: "L644"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# expect_honest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:644](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:644)

```cpp
// ----------------------------------------------------------------------------- criterion 16
// What is asked of a solid some of whose faces are known only as boxes, against the same solid
// with every face evaluated. `boxes` are the boxes of those faces as the test knows them.
void expect_honest(const Loaded& full, const FaceSet& set, const fg::brep::Model& m,
                   const std::vector<Box3>& boxes, std::uint64_t seed, const char* label) {
  const auto to_boxes = [&](Vec3 p) {
    double best = 1e300;
    for (const Box3& b : boxes) {
      const Vec3 d{std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0}),
                   std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0}),
                   std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0})};
      best = std::min(best, norm(d));
    }
    return best;
  };
  std::mt19937_64 rng(seed);
  const int count = full_tier() ? 100000 : 5000;
  const std::vector<Vec3> points = solid_points(m, full.cloud, full.box, rng, count);
  int certified = 0;
  int unknown = 0;
  int failures = 0;
  for (const Vec3& p : points) {
    const FaceSetSample whole = full.set->eval(p);
    const FaceSetSample part = set.eval(p);
    const double distance = magnitude(whole.value).hi();
    const double reach = to_boxes(p);
    const bool sure = part.lower_ok && part.upper_ok;
    certified += sure ? 1 : 0;
    unknown += sure ? 0 : 1;
    const auto fail = [&](const char* what) {
      if (++failures <= 5) {
        ADD_FAILURE() << label << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
                      << ")";
      }
    };
    if (sure) {
      // No certified result differs from the full model beyond its bound.
      if (part.value.hi() < whole.value.lo() || part.value.lo() > whole.value.hi()) {
        fail("a certified result differs from the full model");
      }
      if (!part.has_closest) {
        fail("a certified result has no closest point");
      }
    }
    // Far from those faces: certified, and the same numbers as the full model.
    if (reach > distance + 1e-6) {
      if (!sure) {
        fail("unknown far from the faces that are not evaluated");
      } else if (!(part.value == whole.value)) {
        fail("far from the faces that are not evaluated the value changed");
      }
    }
    // Where one of them is the nearest face: nothing is promised.
    if (reach < magnitude(whole.value).lo() - 1e-6 && sure) {
      fail("certified where a face that is not evaluated is nearer");
    }
  }
  EXPECT_EQ(failures, 0) << label;
  EXPECT_GT(certified, count / 10) << label;
  EXPECT_GT(unknown, count / 100) << label;
  std::cout << "[   info   ] " << label << ": " << certified << " certified, " << unknown
            << " unknown\n";
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSet_15]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Model_19]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[magnitude()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[solid_points()]] - `calls` [INFERRED]
- [[uint64_t_32]] - `references` [EXTRACTED]
- [[vector_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74