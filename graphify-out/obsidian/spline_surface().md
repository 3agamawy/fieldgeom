---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L508"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# spline_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:508](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:508)

```cpp
// A file may refer to the same face a hundred thousand times. The reader stops at a budget
// that an honest file of the same size cannot reach, and says so once.
// ---------------------------------------------------------------- B-spline surfaces
// A B-spline surface is not evaluated before P5. What the reader keeps of it is a box: the
// surface lies inside the box of its control points as long as every weight is positive.
const fg::brep::Surface* spline_surface(const fg::io::ImportResult& r) {
  const fg::brep::Surface* found = nullptr;
  int count = 0;
  for (const fg::io::Part& part : r.parts) {
    for (const fg::brep::Surface& s : part.model.surfaces) {
      if (s.kind == fg::brep::SurfaceKind::BSpline) {
        found = &s;
        ++count;
      } else {
        EXPECT_FALSE(s.boxed) << "only a surface that is not evaluated carries a box";
      }
    }
  }
  EXPECT_EQ(count, 1);
  return count == 1 ? found : nullptr;
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[Surface_2]] - `references` [EXTRACTED]
- [[TEST()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests