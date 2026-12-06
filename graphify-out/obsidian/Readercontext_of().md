---
source_file: "src/step/reader_units.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::context_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::context_of` · in [[reader_units.cpp]] · [src/step/reader_units.cpp:111](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_units.cpp:111)

```cpp
const Reader::Context& Reader::context_of(Inst representation) {
  const Inst ctx = target(get(representation, a_.context_of_items));
  if (ctx == kNoInst) {
    if (without_context_.insert(representation).second) {
      diag(Severity::Warning, "step.no_units", representation,
           label(representation) + " has no context, so no units",
           "millimetres and radians are assumed for it");
    }
    return no_context_;
  }
  const auto it = contexts_.find(ctx);
  if (it != contexts_.end()) return it->second;

  Context c;
  bool have_length = false;
  bool have_angle = false;
  for (const Value& u : list(get(ctx, a_.units))) {
    const Inst unit = target(&u);
    if (unit == kNoInst) continue;
    double factor = 1.0;
    std::string name;
    if (is(unit, Ent::LENGTH_UNIT)) {
      if (unit_factor(unit, true, factor, name, 0)) {
        c.units.length_to_mm = factor;
        c.units.length_name = name;
        have_length = true;
      }
    } else if (is(unit, Ent::PLANE_ANGLE_UNIT)) {
      if (unit_factor(unit, false, factor, name, 0)) {
        c.units.angle_to_rad = factor;
        c.units.angle_name = name;
        have_angle = true;
      }
    } else {
      use(unit);  // solid angles and the like: nothing in a B-rep is measured in them
    }
  }
  c.units.stated = have_length && have_angle;
  if (!c.units.stated) {
    const char* missing = have_length  ? "no unit of angle"
                          : have_angle ? "no unit of length"
                                       : "no units";
    const char* assumed = have_length  ? "radians are assumed"
                          : have_angle ? "millimetres are assumed"
                                       : "millimetres and radians are assumed";
    diag(Severity::Warning, "step.no_units", ctx,
         label(ctx) + " states " + missing + " that this reader can use", assumed);
  }
  for (const Value& u : list(get(ctx, a_.uncertainty))) {
    const Inst measure = target(&u);
    if (measure == kNoInst || !is(measure, Ent::MEASURE_WITH_UNIT)) continue;
    double value = 0.0;
    const Inst unit = target(get(measure, a_.unit_component));
    if (!number(get(measure, a_.value_component), value) || unit == kNoInst ||
        !is(unit, Ent::LENGTH_UNIT)) {
      continue;
    }
    double factor = 1.0;
    std::string name;
    if (!unit_factor(unit, true, factor, name, 0)) continue;
    const double mm = value * factor;
    if (std::isfinite(mm) && mm >= 0.0 && c.stated < 0.0) c.stated = mm;
    use(measure);
  }
  if (state_[ctx] != State::Reported) use(ctx);
  return contexts_.emplace(ctx, std::move(c)).first->second;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-target()]] - `calls` [EXTRACTED]
- [[dot-unit_factor()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Context_5]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_units.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan