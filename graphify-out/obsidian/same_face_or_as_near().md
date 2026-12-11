---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# same_face_or_as_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:197](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:197)

```cpp
// Two faces can be equally near: on an edge, and everywhere outside an edge that sticks out, the
// nearest point is on both. Then either may be named, and rounding picks. The face that is named
// has to be there: the shape at home is asked at points within 0.005 mm of the nearest point,
// and one of them has to give that face. `is_named(point)`: the shape at home names it there.
template <class IsNamed>
void same_face_or_as_near(bool same, const Vec3& nearest, IsNamed&& is_named, Tally& t) {
  if (same) return;
  ++t.other_face;
  std::mt19937_64 rng(0x7135 + t.other_face);
  for (int k = 0; k < 400; ++k) {
    if (is_named(nearest + 5e-3 * Vec3{any(rng), any(rng), any(rng)})) return;
  }
  ++t.not_there;
}
```
<!-- context:end -->

## Connections
- [[TEST()_23]] - `calls` [EXTRACTED]
- [[Tally]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[compare()_1]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301