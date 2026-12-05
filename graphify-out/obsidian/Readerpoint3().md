---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Geometry Reader"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Reader::point3()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::point3` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:21)

```cpp
bool Reader::point3(Inst p, const Context& c, Vec3& out) {
  if (!is(p, Ent::CARTESIAN_POINT)) {
    diag(Severity::Error, "step.unexpected_type", p, label(p) + " stands where a point is needed",
         std::string(kBelow));
    reported(p);
    return false;
  }
  const auto coords = list(get(p, a_.coordinates));
  double v[3] = {0.0, 0.0, 0.0};
  if (coords.size() != 3 || !number(&coords[0], v[0]) || !number(&coords[1], v[1]) ||
      !number(&coords[2], v[2])) {
    diag(Severity::Error, "step.invalid_instance", p, label(p) + " does not have three coordinates",
         std::string(kBelow));
    reported(p);
    return false;
  }
  const double k = c.units.length_to_mm;
  out = {v[0] * k, v[1] * k, v[2] * k};
  if (!is_finite(out)) {
    diag(Severity::Error, "step.invalid_geometry", p,
         label(p) + " lies too far away to be a number in millimetres", std::string(kBelow));
    reported(p);
    return false;
  }
  use(p);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-get()]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Context_3]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader