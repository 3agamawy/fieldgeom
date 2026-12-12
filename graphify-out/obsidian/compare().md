---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L179"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# compare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:179](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:179)

```cpp
// `a` is the answer of the shape at home, `b` that of the moved or turned one at the same point
// of the shape.
void compare(const Answer& a, const Answer& b, double rounding, Tally& t) {
  ++t.points;
  const double room = a.error_bound + b.error_bound + rounding;
  const double apart = std::fabs(a.value - b.value);
  t.unlike += a.status == b.status && apart <= room ? 0 : 1;
  t.other_side +=
      std::fabs(a.value) > room && std::fabs(b.value) > room && (a.value < 0.0) != (b.value < 0.0)
          ? 1
          : 0;
  if (std::isfinite(a.error_bound)) t.widest = std::max(t.widest, a.error_bound);
  if (std::isfinite(b.error_bound)) t.widest = std::max(t.widest, b.error_bound);
  if (std::isfinite(apart)) t.apart = std::max(t.apart, apart);
}
```
<!-- context:end -->

## Connections
- [[Answer_10]] - `references` [EXTRACTED]
- [[Built]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[Tally]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[line_of()]] - `calls` [EXTRACTED]
- [[same_face_or_as_near()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[to_world()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_301