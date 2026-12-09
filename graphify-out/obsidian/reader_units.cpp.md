---
source_file: "src/step/reader_units.cpp"
type: "code"
community: "Community 197"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# reader_units.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/reader_units.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_units.cpp) · 179 lines

Recent commits:

- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Units and stated uncertainty of a representation context.
```

> [!abstract]- Full source (179 lines)
> ```cpp
> // Units and stated uncertainty of a representation context.
> #include <cmath>
>
> #include "reader_impl.h"
>
> namespace fg::step {
> namespace {
>
> // 1e-18 .. 1e21: every SI prefix, and three more decades to go from metres to millimetres.
> // Written as literals, so each is the nearest double to its power of ten.
> constexpr double kPow10[] = {1e-18, 1e-17, 1e-16, 1e-15, 1e-14, 1e-13, 1e-12, 1e-11, 1e-10, 1e-9,
>                              1e-8,  1e-7,  1e-6,  1e-5,  1e-4,  1e-3,  1e-2,  1e-1,  1e0,   1e1,
>                              1e2,   1e3,   1e4,   1e5,   1e6,   1e7,   1e8,   1e9,   1e10,  1e11,
>                              1e12,  1e13,  1e14,  1e15,  1e16,  1e17,  1e18,  1e19,  1e20,  1e21};
>
> bool si_exponent(std::string_view prefix, int& exponent) {
>   static constexpr std::pair<std::string_view, int> kPrefixes[] = {
>       {"EXA", 18},  {"PETA", 15},  {"TERA", 12},   {"GIGA", 9},   {"MEGA", 6},   {"KILO", 3},
>       {"HECTO", 2}, {"DECA", 1},   {"DECI", -1},   {"CENTI", -2}, {"MILLI", -3}, {"MICRO", -6},
>       {"NANO", -9}, {"PICO", -12}, {"FEMTO", -15}, {"ATTO", -18}};
>   for (const auto& [name, e] : kPrefixes) {
>     if (name == prefix) {
>       exponent = e;
>       return true;
>     }
>   }
>   return false;
> }
>
> std::string lower(std::string_view s) {
>   std::string out(s);
>   for (char& c : out) {
>     if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
>   }
>   return out;
> }
>
> constexpr std::string_view kUnitEffect = "the unit cannot be used";
>
> }  // namespace
>
> // One unit of this kind in millimetres (length) or radians (angle).
> bool Reader::unit_factor(Inst unit, bool length, double& factor, std::string& name, int depth) {
>   if (depth > 8) {
>     diag(Severity::Error, "step.unsupported_unit", unit,
>          label(unit) + " is defined through more than eight other units", std::string(kUnitEffect));
>     reported(unit);
>     return false;
>   }
>   if (is(unit, Ent::SI_UNIT)) {
>     const std::string_view unit_name = enum_text(get(unit, a_.si_name));
>     const std::string_view prefix = enum_text(get(unit, a_.si_prefix));
>     int exponent = 0;
>     if ((!prefix.empty() && !si_exponent(prefix, exponent)) ||
>         unit_name != (length ? "METRE" : "RADIAN")) {
>       diag(Severity::Error, "step.unsupported_unit", unit,
>            label(unit) + " is not a " + (length ? "metre" : "radian") +
>                " with one of the SI prefixes",
>            std::string(kUnitEffect));
>       reported(unit);
>       return false;
>     }
>     factor = kPow10[exponent + 18 + (length ? 3 : 0)];
>     name = lower(prefix) + lower(unit_name);
>     use(unit);
>     return true;
>   }
>   if (is(unit, Ent::CONVERSION_BASED_UNIT)) {
>     const Inst measure = follow(unit, a_.conversion_factor, kUnitEffect);
>     if (measure == kNoInst) return false;
>     double value = 0.0;
>     if (!is(measure, Ent::MEASURE_WITH_UNIT) || !number(get(measure, a_.value_component), value) ||
>         !(value > 0.0)) {
>       diag(Severity::Error, "step.invalid_instance", measure,
>            label(measure) + " is not a positive measure with a unit", std::string(kUnitEffect));
>       reported(measure);
>       reported(unit);
>       return false;
>     }
>     const Inst base = follow(measure, a_.unit_component, kUnitEffect);
>     if (base == kNoInst) return false;
>     double base_factor = 1.0;
>     std::string base_name;
>     if (!unit_factor(base, length, base_factor, base_name, depth + 1)) {
>       unusable(unit, a_.conversion_factor, measure, kUnitEffect);
>       return false;
>     }
>     factor = value * base_factor;
>     if (!std::isfinite(factor) || !(factor > 0.0)) {
>       diag(Severity::Error, "step.invalid_instance", unit,
>            label(unit) + " has a conversion factor that is not a usable number",
>            std::string(kUnitEffect));
>       reported(unit);
>       return false;
>     }
>     name = lower(text(get(unit, a_.unit_name)));
>     if (name.empty()) name = "unit";
>     use(unit);
>     use(measure);
>     const Inst dims = target(get(unit, a_.dimensions));
>     if (dims != kNoInst) use(dims);
>     return true;
>   }
>   diag(Severity::Error, "step.unsupported_unit", unit,
>        label(unit) + " is neither an SI unit nor a unit defined by a conversion factor",
>        std::string(kUnitEffect));
>   reported(unit);
>   return false;
> }
>
> const Reader::Context& Reader::context_of(Inst representation) {
>   const Inst ctx = target(get(representation, a_.context_of_items));
>   if (ctx == kNoInst) {
>     if (without_context_.insert(representation).second) {
>       diag(Severity::Warning, "step.no_units", representation,
>            label(representation) + " has no context, so no units",
>            "millimetres and radians are assumed for it");
>     }
>     return no_context_;
>   }
>   const auto it = contexts_.find(ctx);
>   if (it != contexts_.end()) return it->second;
>
>   Context c;
>   bool have_length = false;
>   bool have_angle = false;
>   for (const Value& u : list(get(ctx, a_.units))) {
>     const Inst unit = target(&u);
>     if (unit == kNoInst) continue;
>     double factor = 1.0;
>     std::string name;
>     if (is(unit, Ent::LENGTH_UNIT)) {
>       if (unit_factor(unit, true, factor, name, 0)) {
>         c.units.length_to_mm = factor;
>         c.units.length_name = name;
>         have_length = true;
>       }
>     } else if (is(unit, Ent::PLANE_ANGLE_UNIT)) {
>       if (unit_factor(unit, false, factor, name, 0)) {
>         c.units.angle_to_rad = factor;
>         c.units.angle_name = name;
>         have_angle = true;
>       }
>     } else {
>       use(unit);  // solid angles and the like: nothing in a B-rep is measured in them
>     }
>   }
>   c.units.stated = have_length && have_angle;
>   if (!c.units.stated) {
>     const char* missing = have_length  ? "no unit of angle"
>                           : have_angle ? "no unit of length"
>                                        : "no units";
>     const char* assumed = have_length  ? "radians are assumed"
>                           : have_angle ? "millimetres are assumed"
>                                        : "millimetres and radians are assumed";
>     diag(Severity::Warning, "step.no_units", ctx,
>          label(ctx) + " states " + missing + " that this reader can use", assumed);
>   }
>   for (const Value& u : list(get(ctx, a_.uncertainty))) {
>     const Inst measure = target(&u);
>     if (measure == kNoInst || !is(measure, Ent::MEASURE_WITH_UNIT)) continue;
>     double value = 0.0;
>     const Inst unit = target(get(measure, a_.unit_component));
>     if (!number(get(measure, a_.value_component), value) || unit == kNoInst ||
>         !is(unit, Ent::LENGTH_UNIT)) {
>       continue;
>     }
>     double factor = 1.0;
>     std::string name;
>     if (!unit_factor(unit, true, factor, name, 0)) continue;
>     const double mm = value * factor;
>     if (std::isfinite(mm) && mm >= 0.0 && c.stated < 0.0) c.stated = mm;
>     use(measure);
>   }
>   if (state_[ctx] != State::Reported) use(ctx);
>   return contexts_.emplace(ctx, std::move(c)).first->second;
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[P1.5 units and contexts]] - `implements` [INFERRED]
- [[Readercontext_of()]] - `contains` [EXTRACTED]
- [[Readerunit_factor()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[lower()]] - `contains` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[si_exponent()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_197