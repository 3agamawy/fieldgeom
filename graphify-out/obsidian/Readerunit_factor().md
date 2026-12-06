---
source_file: "src/step/reader_units.cpp"
type: "code"
community: "Geometry Reader"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Reader::unit_factor()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::unit_factor` · in [[reader_units.cpp]] · [src/step/reader_units.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_units.cpp:43)

```cpp
// One unit of this kind in millimetres (length) or radians (angle).
bool Reader::unit_factor(Inst unit, bool length, double& factor, std::string& name, int depth) {
  if (depth > 8) {
    diag(Severity::Error, "step.unsupported_unit", unit,
         label(unit) + " is defined through more than eight other units", std::string(kUnitEffect));
    reported(unit);
    return false;
  }
  if (is(unit, Ent::SI_UNIT)) {
    const std::string_view unit_name = enum_text(get(unit, a_.si_name));
    const std::string_view prefix = enum_text(get(unit, a_.si_prefix));
    int exponent = 0;
    if ((!prefix.empty() && !si_exponent(prefix, exponent)) ||
        unit_name != (length ? "METRE" : "RADIAN")) {
      diag(Severity::Error, "step.unsupported_unit", unit,
           label(unit) + " is not a " + (length ? "metre" : "radian") +
               " with one of the SI prefixes",
           std::string(kUnitEffect));
      reported(unit);
      return false;
    }
    factor = kPow10[exponent + 18 + (length ? 3 : 0)];
    name = lower(prefix) + lower(unit_name);
    use(unit);
    return true;
  }
  if (is(unit, Ent::CONVERSION_BASED_UNIT)) {
    const Inst measure = follow(unit, a_.conversion_factor, kUnitEffect);
    if (measure == kNoInst) return false;
    double value = 0.0;
    if (!is(measure, Ent::MEASURE_WITH_UNIT) || !number(get(measure, a_.value_component), value) ||
        !(value > 0.0)) {
      diag(Severity::Error, "step.invalid_instance", measure,
           label(measure) + " is not a positive measure with a unit", std::string(kUnitEffect));
      reported(measure);
      reported(unit);
      return false;
    }
    const Inst base = follow(measure, a_.unit_component, kUnitEffect);
    if (base == kNoInst) return false;
    double base_factor = 1.0;
    std::string base_name;
    if (!unit_factor(base, length, base_factor, base_name, depth + 1)) {
      unusable(unit, a_.conversion_factor, measure, kUnitEffect);
      return false;
    }
    factor = value * base_factor;
    if (!std::isfinite(factor) || !(factor > 0.0)) {
      diag(Severity::Error, "step.invalid_instance", unit,
           label(unit) + " has a conversion factor that is not a usable number",
           std::string(kUnitEffect));
      reported(unit);
      return false;
    }
    name = lower(text(get(unit, a_.unit_name)));
    if (name.empty()) name = "unit";
    use(unit);
    use(measure);
    const Inst dims = target(get(unit, a_.dimensions));
    if (dims != kNoInst) use(dims);
    return true;
  }
  diag(Severity::Error, "step.unsupported_unit", unit,
       label(unit) + " is neither an SI unit nor a unit defined by a conversion factor",
       std::string(kUnitEffect));
  reported(unit);
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-enum_text()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-target()]] - `calls` [EXTRACTED]
- [[dot-text()_1]] - `calls` [EXTRACTED]
- [[dot-unit_factor()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[lower()]] - `calls` [EXTRACTED]
- [[reader_units.cpp]] - `contains` [EXTRACTED]
- [[si_exponent()]] - `calls` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader