---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 28"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# judge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:125](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:125)

```cpp
void judge(const Part& part, const view::Camera& camera, const view::DirectView& picture,
           Counts& counts) {
  ASSERT_EQ(picture.hit.size(), std::size_t{camera.width} * camera.rows) << picture.note;
  const double far = 4.0 * norm(part.program->bounds.hi - part.program->bounds.lo);
  for (std::uint32_t row = 0; row < camera.rows; ++row) {
    for (std::uint32_t column = 0; column < camera.width; ++column) {
      const std::size_t n = std::size_t{row} * camera.width + column;
      const view::Ray ray = view::ray(camera, column + 0.5, row + 0.5);
      const fg::query::RayHit truth = fg::query::ray_cast(*part.program, ray.origin, ray.way, far);
      const view::Hit shown = picture.hit[n];
      ++counts.pixels;
      counts.certified += shown == view::Hit::Certified;
      counts.not_proven += shown == view::Hit::NotProven;
      counts.open += shown == view::Hit::Open;
      if (truth.certain && truth.hit && shown == view::Hit::None) ++counts.missed;
      if (truth.certain && !truth.hit && shown == view::Hit::Certified) ++counts.made_up;
      if (shown != view::Hit::Certified) continue;
      const Vec3 at = ray.origin + picture.t[n] * ray.way;
      const fg::eval::Detail there = fg::eval::evaluate(*part.program, at);
      const double least = there.distance.lo() > 0.0   ? there.distance.lo()
                           : there.distance.hi() < 0.0 ? -there.distance.hi()
                                                       : 0.0;
      if (least > picture.within[n] + 1e-9) ++counts.too_far;
      // The view may stop before the reference does: where a line grazes a wall, a point that
      // is proven to lie within its stated bound of the surface comes before the line's own
      // crossing, and `too_far` above has checked that bound. It may never stop behind it:
      // that would be a wall the view went through.
      if (truth.certain && truth.hit && !truth.started_inside &&
          picture.t[n] - truth.t > picture.tolerance + truth.within + 1e-9) {
        ++counts.off;
      }
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[Camera_7]] - `references` [EXTRACTED]
- [[Counts]] - `references` [EXTRACTED]
- [[CutCounts]] - `references` [EXTRACTED]
- [[CutPlane]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[Part_7]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28