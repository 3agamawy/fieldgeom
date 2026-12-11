---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 123"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# compare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:52)

```cpp
// Every certified answer lies within its stated bound of the reference, has the right side, and
// names a face that is as near as the nearest one.
Tally compare(const std::string& name, const Bricks& b, const std::vector<Vec3>& points) {
  std::vector<brick::Answer> got(points.size());
  evaluate(b, points, got, std::max(1U, std::thread::hardware_concurrency()));
  Tally t;
  t.points = points.size();
  for (std::size_t i = 0; i < points.size(); ++i) {
    const brick::Answer& a = got[i];
    if (a.state == brick::kAskReference) {
      ++t.redone;
      continue;
    }
    const FaceSetSample s = b.set->eval(points[i]);
    const auto fail = [&](const std::string& what) {
      if (++t.wrong <= 5) {
        ADD_FAILURE() << name << " at (" << points[i].x << ", " << points[i].y << ", "
                      << points[i].z << "): " << what << ". Bricks " << a.value << " +- " << a.bound
                      << " face " << a.face << ", reference [" << s.value.lo() << ", "
                      << s.value.hi() << "] face " << s.face;
      }
    };
    if (a.state == brick::kUnknown) {
      ++t.unknown;
      if (s.lower_ok && s.upper_ok) {
        fail("the reference knows this point");
      }
      continue;
    }
    // Where a face that is not evaluated is just as near, the reference says nothing. The distance
    // is known all the same, as long as that face is not nearer by more than the bound.
    if ((!s.lower_ok || !s.upper_ok) &&
        !(b.set->unevaluated(points[i]) >= std::fabs(a.value) - a.bound)) {
      fail("the reference does not know this point");
      continue;
    }
    // What the reference adds for the gaps of the file (s.gaps: those of the faces near the point)
    // is the same on both sides. Of a point that those gaps put on the surface it gives the
    // largest distance only.
    const bool one_sided = s.sign_by == fg::brep::SignBy::Surface;
    const double own = one_sided ? 0.0 : std::max(0.0, s.value.rad() - s.gaps);
    const double off = std::fabs(static_cast<double>(a.value) - s.value.mid());
    const double size_off =
        std::fabs(std::fabs(static_cast<double>(a.value)) -
                  (one_sided ? std::max(0.0, s.value.hi() - s.gaps) : std::fabs(s.value.mid())));
    const double error = one_sided ? size_off : off;
    // Where the edges of a file miss each other, a spot as small as the gap is inside a face by
    // one rule and outside it by another. The two may then differ by what the gaps allow.
    if (b.slack > 1e-9 && error > a.bound + own && error <= a.bound + own + b.slack) {
      ++t.in_gaps;
      continue;
    }
    t.worst_error = std::max(t.worst_error, error);
    t.worst_bound = std::max(t.worst_bound, static_cast<double>(a.bound));
    t.used = std::max(t.used, error / a.bound);
    if (error > a.bound + own) {
      fail("outside the stated bound by " + std::to_string(error - a.bound));
    }
    const double length = std::hypot(a.gx, a.gy, a.gz);
    if (!(std::fabs(length - 1.0) < 1e-4)) {
      fail("the gradient is not a unit vector");
    }
  }
  return t;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[TEST()_34]] - `calls` [EXTRACTED]
- [[Tally_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[vector_99]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123