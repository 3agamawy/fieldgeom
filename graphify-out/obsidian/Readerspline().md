---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 7"
location: "L386"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# Reader::spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::spline` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:386](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:386)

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
  if (!knots_of(c, a_.knot_multiplicities, a_.spline_knots, n, degree, kNoData, out.knots)) {
    return brep::kNoIndex;
  }

  if (is(c, Ent::RATIONAL_B_SPLINE_CURVE)) {
    const Value* weight_value = get(c, a_.weights_data);
    if (weight_value == nullptr || weight_value->kind != ValueKind::List) {
      return missing("lacks its weights");
    }
    const auto weights = list(weight_value);
    if (weights.size() != n) {
      return wrong("has " + std::to_string(weights.size()) + " weight(s) for " + std::to_string(n) +
                   " control point(s)");
    }
    out.weights.reserve(n);
    for (const Value& v : weights) {
      double w = 0.0;
      if (!number(&v, w)) return missing("has a weight that is not a number");
      if (!(w > 0.0) || !std::isfinite(w)) return wrong("has a weight that is not positive");
      out.weights.push_back(w);
    }
  }
  part_->model.splines.push_back(std::move(out));
  return static_cast<std::uint32_t>(part_->model.splines.size() - 1);
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-knots_of()]] - `calls` [EXTRACTED]
- [[dot-label()_1]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_105]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7