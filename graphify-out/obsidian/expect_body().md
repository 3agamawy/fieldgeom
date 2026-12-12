---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L685"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# expect_body()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:685](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:685)

```cpp
void expect_body(const char* name, const FaceSet& set, const Body& body, bool pockets,
                 std::mt19937_64& rng) {
  const int count = full_tier() ? 20000 : 1500;
  const fg::Box3 box = set.info().bounds;
  const Vec3 size = box.hi - box.lo;
  int two_sided = 0;
  int one_sided = 0;
  int none = 0;
  int failures = 0;
  const auto fail = [&](const char* what, Vec3 p, const FaceSetSample& s) {
    if (++failures <= 5) {
      ADD_FAILURE() << name << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
                    << "): value [" << s.value.lo() << ", " << s.value.hi() << "] " << s.lower_ok
                    << s.upper_ok << ", the surface goes around it " << body.around(p)
                    << " times, the boundary is " << to_points(body.boundary, p) << " away";
    }
  };
  for (int i = 0; i < count; ++i) {
    const Vec3 p{box.lo.x + size.x * draw(rng, -0.2, 1.2), box.lo.y + size.y * draw(rng, -0.2, 1.2),
                 box.lo.z + size.z * draw(rng, -0.2, 1.2)};
    const FaceSetSample s = set.eval(p);
    const int around = body.around(p);
    const double far = to_points(body.boundary, p);
    if (around < 0) {
      // Wrapped the wrong way round: no side is right.
      none += 1;
      if ((s.lower_ok || s.upper_ok) && s.clear > 1e-3) {
        fail("a side", p, s);
      }
      continue;
    }
    if (s.clear > 1e-6 &&
        !(around > 0 ? s.upper_ok && s.value.hi() < 0.0 : s.lower_ok && s.value.lo() > 0.0)) {
      fail("not the right side", p, s);
    }
    const double lo = around > 0 ? -s.value.hi() : s.value.lo();
    const double hi = around > 0 ? -s.value.lo() : s.value.hi();
    if (lo > far + 1e-9) {
      fail("farther than the boundary", p, s);
    }
    if (s.lower_ok && s.upper_ok) {
      ++two_sided;
      if (hi < far - body.cover) {
        fail("nearer than the boundary", p, s);
      }
    } else {
      ++one_sided;
      if (around == 0 && !pockets) {
        fail("outside, and no full answer", p, s);
      }
      if (s.has_closest) {
        fail("a nearest point that is not on the boundary", p, s);
      }
    }
  }
  // On the surface: a full answer where it is the boundary, and an end above where it is inside.
  int on = 0;
  for (int i = 0; i < 200; ++i) {
    const FaceSetSample s = set.eval(body.boundary[rng() % body.boundary.size()]);
    on += s.lower_ok && s.upper_ok && s.value.lo() > -1e-5 && s.value.hi() < 1e-5 ? 1 : 0;
    if (!body.inner.empty()) {
      const Vec3 q = body.inner[rng() % body.inner.size()];
      const FaceSetSample in = set.eval(q);
      if (in.lower_ok || in.has_closest || !in.upper_ok || in.value.hi() > 1e-5) {
        fail("a surface inside the body", q, in);
      }
    }
  }
  EXPECT_GE(on, 190) << name;  // an edge of the body has no one side on either side of it
  EXPECT_EQ(failures, 0) << name;
  EXPECT_GT(two_sided, pockets ? 0 : count / 2) << name;  // a pocket may be most of the box
  std::printf(
      "[ measured ] %s: %d points, %d with a full answer, %d at least so far, %d where the surface "
      "is inside out\n",
      name, count, two_sided, one_sided, none);
}
```
<!-- context:end -->

## Connections
- [[Body_1]] - `references` [EXTRACTED]
- [[FaceSet_19]] - `references` [EXTRACTED]
- [[TEST()_31]] - `calls` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[mt19937_64_11]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[to_points()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354