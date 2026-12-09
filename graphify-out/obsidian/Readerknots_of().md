---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 284"
location: "L295"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# Reader::knots_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::knots_of` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:295](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:295)

```cpp
bool Reader::knots_of(Inst c, Attr multiplicities, Attr knot_list, std::size_t n,
                      std::int64_t degree, std::string_view effect, std::vector<double>& out) {
  const auto missing = [&](const std::string& what) {
    diag(Severity::Error, "step.invalid_instance", c, label(c) + " " + what, std::string(effect));
    return false;
  };
  const auto wrong = [&](const std::string& what) {
    diag(Severity::Error, "step.invalid_geometry", c, label(c) + " " + what, std::string(effect));
    return false;
  };
  const auto p = static_cast<std::size_t>(degree);
  const std::string size_text =
      std::to_string(n) + " control point(s) and degree " + std::to_string(degree);
  if (n < p + 1) return wrong("has " + size_text + ": too few points");
  // The knots: stated with how often each one counts, or implied by the kind of the curve.
  const std::size_t needed = n + p + 1;
  out.clear();
  out.reserve(needed);
  if (is(c, Ent::B_SPLINE_CURVE_WITH_KNOTS) || is(c, Ent::B_SPLINE_SURFACE_WITH_KNOTS)) {
    const Value* mult_value = get(c, multiplicities);
    const Value* knot_value = get(c, knot_list);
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
      if (out.size() + static_cast<std::size_t>(mult) > needed) {
        return wrong("has more knots than " + size_text + " need, which is " +
                     std::to_string(needed));
      }
      out.insert(out.end(), static_cast<std::size_t>(mult), knot);
    }
  } else if (is(c, Ent::BEZIER_CURVE) || is(c, Ent::BEZIER_SURFACE)) {
    // Pieces of `degree + 1` points that share their end points.
    if ((n - 1) % p != 0) {
      return wrong("has " + size_text + ": that is not a whole number of Bezier pieces");
    }
    const std::size_t pieces = (n - 1) / p;
    out.insert(out.end(), p + 1, 0.0);
    for (std::size_t i = 1; i < pieces; ++i) {
      out.insert(out.end(), p, static_cast<double>(i));
    }
    out.insert(out.end(), p + 1, static_cast<double>(pieces));
  } else if (is(c, Ent::QUASI_UNIFORM_CURVE) || is(c, Ent::QUASI_UNIFORM_SURFACE)) {
    // It reaches its two end points, and its knots in between are evenly spaced.
    const std::size_t spans = n - p;
    out.insert(out.end(), p + 1, 0.0);
    for (std::size_t i = 1; i < spans; ++i) out.push_back(static_cast<double>(i));
    out.insert(out.end(), p + 1, static_cast<double>(spans));
  } else if (is(c, Ent::UNIFORM_CURVE) || is(c, Ent::UNIFORM_SURFACE)) {
    // Evenly spaced knots and none repeated, with the curve starting at parameter 0.
    for (std::size_t i = 0; i < needed; ++i) {
      out.push_back(static_cast<double>(i) - static_cast<double>(p));
    }
  } else {
    return missing("does not say which kind of B-spline it is, so its knots are not known");
  }
  if (out.size() != needed) {
    return wrong("has " + std::to_string(out.size()) + " knot(s): " + size_text + " need " +
                 std::to_string(needed));
  }
  std::size_t run = 1;
  for (std::size_t i = 0; i < needed; ++i) {
    if (!std::isfinite(out[i])) return wrong("has a knot that is not a finite number");
    if (i == 0) continue;
```
*… 10 more lines: [src/step/reader_geometry.cpp:295-384](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:295)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[int64_t_7]] - `references` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[size_t_36]] - `references` [EXTRACTED]
- [[string_view_34]] - `references` [EXTRACTED]
- [[vector_74]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284