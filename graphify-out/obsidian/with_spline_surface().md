---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L559"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# with_spline_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:559](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:559)

```cpp
// The surface of bracket_bspline.stp, written again with other data. `points` and `weights` are
// the texts of the two lists; without weights the surface is not rational.
std::string with_spline_surface(const std::string& points, const std::string& weights) {
  std::string text = read_file("bracket_bspline.stp");
  const std::size_t at = text.find("=B_SPLINE_SURFACE_WITH_KNOTS(");
  const std::size_t end = text.find(";", at);
  EXPECT_TRUE(at != std::string::npos && end != std::string::npos);
  if (at == std::string::npos || end == std::string::npos) return text;
  const std::string knots = "(2,2),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.";
  std::string entity;
  if (weights.empty()) {
    entity = "=B_SPLINE_SURFACE_WITH_KNOTS('',1,1," + points + ",.PLANE_SURF.,.F.,.F.,.F.," +
             knots + ")";
  } else {
    entity = "=(BOUNDED_SURFACE()B_SPLINE_SURFACE(1,1," + points +
             ",.PLANE_SURF.,.F.,.F.,.F.)B_SPLINE_SURFACE_WITH_KNOTS(" + knots +
             ")GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_SURFACE(" + weights +
             ")REPRESENTATION_ITEM('')SURFACE())";
  }
  text.replace(at, end - at, entity);
  return text;
}
```
<!-- context:end -->

## Connections
- [[TEST()]] - `calls` [EXTRACTED]
- [[read_file()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests