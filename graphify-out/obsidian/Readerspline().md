---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L257"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::spline` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:257](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:257)

```cpp
std::uint32_t Reader::spline(Inst c) {
  const auto missing = [&](const std::string& what) {
    diag(Severity::Error, "step.invalid_instance", c, label(c) + " " + what, std::string(kNoData));
    return brep::kNoIndex;
  };
  const auto wrong = [&](const std::string& what) {
    diag(Severity::Error, "step.invalid_geometry", c, label(c) + " " + what, std::string(kNoData));
    return brep::kNoIndex;
  };
  brep::BSplineCurve out;
  const Value* degree_value = get(c, a_.spline_degree);
  if (degree_value == nullptr || degree_value->kind != ValueKind::Integer) {
    return missing("does not state its degree");
  }
  const std::int64_t degree = degree_value->integer;
  if (degree < 1) return wrong("has degree " + std::to_string(degree) + ": 1 is the least");
  if (degree > kMaxSplineDegree) {
    diag(Severity::Warning, "step.unsupported_curve", c,
         label(c) + " has degree " + std::to_string(degree) + ": curves are drawn up to degree " +
             std::to_string(kMaxSplineDegree),
         std::string(kNoData));
    return brep::kNoIndex;
  }
  out.degree = static_cast<std::uint32_t>(degree);

  const auto refs = list(get(c, a_.control_points_list));
  if (refs.empty()) return missing("has no list of control points");
  out.points.reserve(refs.size());
  for (const Value& v : refs) {
    if (stopped()) return brep::kNoIndex;
    const Inst p = follow_item(c, a_.control_points_list, v, kNoData);
    if (p == kNoInst) return brep::kNoIndex;
    Vec3 q;
    if (!point3(p, *ctx_, q)) {
      unusable(c, a_.control_points_list, p, kNoData);
      return brep::kNoIndex;
    }
    out.points.push_back(q);
  }
  const std::size_t n = out.points.size();
  const std::string size_text =
      std::to_string(n) + " control point(s) and degree " + std::to_string(degree);
  if (n < out.degree + 1) return wrong("has " + size_text + ": too few points");

  // The knots: stated with how often each one counts, or implied by the kind of the curve.
  const std::size_t needed = n + out.degree + 1;
  out.knots.reserve(needed);
  if (is(c, Ent::B_SPLINE_CURVE_WITH_KNOTS)) {
    const Value* mult_value = get(c, a_.knot_multiplicities);
    const Value* knot_value = get(c, a_.spline_knots);
    if (mult_value == nullptr || mult_value->kind != ValueKind::List || knot_value == nullptr ||
        knot_value->kind != ValueKind::List) {
      return missing("lacks its knots or how often each one counts");
    }
    const auto mults = list(mult_value);
    const auto knots = list(knot_value);
    if (mults.size() != knots.size()) {
      return wrong("lists " + std::to_string(knots.size()) + " knot(s) and " +
                   std::to_string(mults.size()) + " multiplicities");
    }
    for (std::size_t i = 0; i < knots.size(); ++i) {
      double knot = 0.0;
      if (mults[i].kind != ValueKind::Integer || !number(&knots[i], knot)) {
        return missing("has a knot or a multiplicity that is not a number");
      }
      const std::int64_t mult = mults[i].integer;
      if (mult < 1 || mult > degree + 1) {
        return wrong("counts a knot " + std::to_string(mult) + " times: degree " +
                     std::to_string(degree) + " allows 1 to " + std::to_string(degree + 1));
      }
      if (out.knots.size() + static_cast<std::size_t>(mult) > needed) {
        return wrong("has more knots than " + size_text + " need, which is " +
                     std::to_string(needed));
      }
      out.knots.insert(out.knots.end(), static_cast<std::size_t>(mult), knot);
    }
  } else if (is(c, Ent::BEZIER_CURVE)) {
    // Pieces of `degree + 1` points that share their end points.
    if ((n - 1) % out.degree != 0) {
      return wrong("has " + size_text + ": that is not a whole number of Bezier pieces");
```
*… 58 more lines: [src/step/reader_geometry.cpp:257-394](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:257)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan