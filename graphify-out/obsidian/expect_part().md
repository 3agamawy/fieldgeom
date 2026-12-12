---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 287"
location: "L223"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# expect_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:223](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:223)

```cpp
void expect_part(const fg::io::Part& part, const XPart& x, const std::string& group) {
  const fg::brep::Model& m = part.model;
  const bool lenient = group == "damaged";
  SCOPED_TRACE(std::string("part \"") + x.name + "\"");
  EXPECT_EQ(part.units.length_to_mm, x.length);
  EXPECT_EQ(part.units.angle_to_rad, x.angle);
  EXPECT_TRUE(within_ulp(part.stated_tolerance, x.stated, 0.0))
      << part.stated_tolerance << " vs " << x.stated;
  if (x.measured >= 0.0) {
    // Criterion 8: the constructed displacement, within rounding.
    EXPECT_NEAR(part.check.measured_tolerance, x.measured, 1e-9 * std::max(1.0, x.measured));
  } else if (group == "valid" || group == "units" || group == "assembly") {
    EXPECT_LE(part.check.measured_tolerance, 1e-9);
  }

  // Criterion 3: counts and values. Every entity the generator wrote is there, nothing else.
  if (!lenient) {
    EXPECT_EQ(m.vertices.size(), x.vertices.size());
    // The curves that surfaces sweep are kept with those of the edges.
    const auto swept = std::count_if(m.surfaces.begin(), m.surfaces.end(),
                                     [](const auto& s) { return s.curve != fg::brep::kNoIndex; });
    EXPECT_EQ(m.curves.size(), x.curves.size() + static_cast<std::size_t>(swept));
    EXPECT_EQ(m.surfaces.size(), x.surfaces.size());
    EXPECT_EQ(m.edges.size(), x.edges.size());
    EXPECT_EQ(m.faces.size(), x.faces.size());
  }
  EXPECT_EQ(m.solids.size(), x.solids.size());

  const auto vindex = by_entity(m.vertices);
  for (const XVertex& v : x.vertices) {
    auto it = vindex.find(v.id);
    if (it == vindex.end()) {
      if (!lenient) ADD_FAILURE() << "vertex #" << v.id << " is missing";
      continue;
    }
    expect_vec(m.vertices[it->second].point, v.p, "vertex #" + std::to_string(v.id));
  }
  expect_geometry(m.curves, x.curves, "curve", lenient);
  expect_geometry(m.surfaces, x.surfaces, "surface", lenient);

  auto id_of_vertex = [&](std::uint32_t i) -> std::uint64_t {
    return i < m.vertices.size() ? m.vertices[i].source.entity_id : 0;
  };
  const auto eindex = by_entity(m.edges);
  for (const XEdge& xe : x.edges) {
    const std::string tag = "edge #" + std::to_string(xe.id);
    auto it = eindex.find(xe.id);
    if (it == eindex.end()) {
      if (!lenient) ADD_FAILURE() << tag << " is missing";
      continue;
    }
    const fg::brep::Edge& e = m.edges[it->second];
    ASSERT_LT(e.curve, m.curves.size()) << tag;
    EXPECT_EQ(m.curves[e.curve].source.entity_id, xe.curve) << tag;
    EXPECT_EQ(id_of_vertex(e.v0), xe.v0) << tag;
    EXPECT_EQ(id_of_vertex(e.v1), xe.v1) << tag;
    EXPECT_EQ(e.same_sense, xe.same) << tag;
    // The range is computed, not stated: it agrees to rounding of a few operations. On a
    // B-spline curve it is found by a search, to about 1e-9 of the curve's range.
    const bool searched = m.curves[e.curve].kind == fg::brep::CurveKind::BSpline;
    const double tol =
        (searched ? 1e-7 : 1e-12) * std::max({1.0, std::fabs(xe.t0), std::fabs(xe.t1)});
    EXPECT_NEAR(e.t0, xe.t0, tol) << tag;
    EXPECT_NEAR(e.t1, xe.t1, tol) << tag;
  }

  const auto findex = by_entity(m.faces);
  for (const XFace& xf : x.faces) {
    const std::string tag = "face #" + std::to_string(xf.id);
    auto it = findex.find(xf.id);
    if (it == findex.end()) {
      if (!lenient) ADD_FAILURE() << tag << " is missing";
      continue;
    }
    const fg::brep::Face& f = m.faces[it->second];
    ASSERT_LT(f.surface, m.surfaces.size()) << tag;
    const std::uint64_t surface_id = m.surfaces[f.surface].source.entity_id;
    // A face whose surface could not be read keeps a stand-in without an id.
    if (!(lenient && surface_id == 0)) EXPECT_EQ(surface_id, xf.surface) << tag;
    EXPECT_EQ(f.same_sense, xf.same) << tag;
```
*… 66 more lines: [tests/reader_test.cpp:223-368](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:223)*
<!-- context:end -->

## Connections
- [[Part_16]] - `references` [EXTRACTED]
- [[TEST_P()_1]] - `calls` [EXTRACTED]
- [[XPart]] - `references` [EXTRACTED]
- [[by_entity()]] - `calls` [EXTRACTED]
- [[expect_geometry()]] - `calls` [EXTRACTED]
- [[expect_vec()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same_cycle()]] - `calls` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[within_ulp()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287