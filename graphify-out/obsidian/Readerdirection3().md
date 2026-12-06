---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::direction3()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::direction3` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:53)

```cpp
bool Reader::direction3(Inst d, Vec3& out) {
  if (!is(d, Ent::DIRECTION)) {
    diag(Severity::Error, "step.unexpected_type", d,
         label(d) + " stands where a direction is needed", std::string(kBelow));
    reported(d);
    return false;
  }
  const auto ratios = list(get(d, a_.direction_ratios));
  double v[3] = {0.0, 0.0, 0.0};
  if (ratios.size() != 3 || !number(&ratios[0], v[0]) || !number(&ratios[1], v[1]) ||
      !number(&ratios[2], v[2])) {
    diag(Severity::Error, "step.invalid_instance", d, label(d) + " does not have three components",
         std::string(kBelow));
    reported(d);
    return false;
  }
  out = {v[0], v[1], v[2]};
  use(d);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan