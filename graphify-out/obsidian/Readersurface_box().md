---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 7"
location: "L455"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# Reader::surface_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface_box` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:455](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:455)

```cpp
// A B-spline surface is a weighted mean of its control points, with weights that are never
// negative as long as the surface's own weights are positive. So it lies inside their box. The
// knots do not matter for that.
bool Reader::surface_box(Inst s, std::string_view face_text, brep::BSplineSurface& data,
                         Box3& out) {
  const auto fail = [&](std::string_view code, const std::string& what) {
    diag(Severity::Error, code, s,
         label(s) + " " + what + ": it is the surface of " + std::string(face_text),
         std::string(kNoBox));
    return false;
  };
  const auto missing = [&](const std::string& what) { return fail("step.invalid_instance", what); };
  const auto wrong = [&](const std::string& what) { return fail("step.invalid_geometry", what); };

  std::size_t least[2] = {0, 0};
  const Attr degree_attr[2] = {a_.surface_u_degree, a_.surface_v_degree};
  for (int k = 0; k < 2; ++k) {
    const Value* degree = get(s, degree_attr[k]);
    if (degree == nullptr || degree->kind != ValueKind::Integer) {
      return missing("does not state its two degrees");
    }
    if (degree->integer < 1) {
      return wrong("has degree " + std::to_string(degree->integer) + ": 1 is the least");
    }
    // A degree beyond any real surface: more points than that are never asked for.
    least[k] = static_cast<std::size_t>(std::min<std::int64_t>(degree->integer, 1 << 20)) + 1;
    (k == 0 ? data.degree_u : data.degree_v) = static_cast<std::uint32_t>(least[k] - 1);
  }

  const Value* grid = get(s, a_.surface_points);
  const auto rows = list(grid);
  if (rows.empty()) return missing("has no grid of control points");
  if (rows.size() < least[0]) {
    return wrong("has " + std::to_string(rows.size()) + " row(s) of control points: its degree " +
                 "needs " + std::to_string(least[0]));
  }
  std::size_t columns = 0;
  bool first = true;
  Box3 box{};
  for (const Value& row : rows) {
    if (row.kind != ValueKind::List) return missing("has control points that are not in rows");
    const auto points = list(&row);
    if (first) {
      columns = points.size();
      if (columns < least[1]) {
        return wrong("has " + std::to_string(columns) + " control point(s) in a row: its " +
                     "degree needs " + std::to_string(least[1]));
      }
    } else if (points.size() != columns) {
      return wrong("has rows of control points of different lengths");
    }
    for (const Value& v : points) {
      if (stopped()) return false;
      const Inst p = follow_item(s, a_.surface_points, v, kNoBox);
      if (p == kNoInst) return false;
      Vec3 q;
      if (!point3(p, *ctx_, q)) {
        unusable(s, a_.surface_points, p, kNoBox);
        return false;
      }
      box = first ? Box3{q, q} : hull(box, Box3{q, q});
      first = false;
      data.points.push_back(q);
    }
  }
  data.rows = static_cast<std::uint32_t>(rows.size());

  if (is(s, Ent::RATIONAL_B_SPLINE_SURFACE)) {
    const Value* weight_value = get(s, a_.surface_weights);
    if (weight_value == nullptr || weight_value->kind != ValueKind::List) {
      return missing("lacks its weights");
    }
    const auto weight_rows = list(weight_value);
    if (weight_rows.size() != rows.size()) {
      return wrong("has " + std::to_string(weight_rows.size()) + " row(s) of weights for " +
                   std::to_string(rows.size()) + " row(s) of control points");
    }
    for (const Value& row : weight_rows) {
      if (row.kind != ValueKind::List) return missing("has weights that are not in rows");
      const auto weights = list(&row);
```
*… 16 more lines: [src/step/reader_geometry.cpp:452-547](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:452)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()_1]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[BSplineSurface]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[string_view_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7