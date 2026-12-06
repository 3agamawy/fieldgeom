---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L357"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Reader::build_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::build_part` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:357](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:357)

```cpp
void Reader::build_part(std::uint32_t g) {
  Group& group = groups_[g];
  io::Part part;
  part_ = &part;
  const Context* first = nullptr;
  for (std::uint32_t k : group.reps) {
    const RepInfo& rep = reps_[k];
    if (rep.solids.empty()) continue;
    const Context& c = context_of(rep.inst);
    ctx_ = &c;
    ++stamp_;
    if (first == nullptr) {
      first = &c;
      part.units = c.units;
      part.stated_tolerance = c.stated;
      part.source = src(rep.inst);
    } else if (c.units.length_to_mm != first->units.length_to_mm ||
               c.units.angle_to_rad != first->units.angle_to_rad) {
      diag(Severity::Warning, "step.mixed_units", rep.inst,
           label(rep.inst) + " states other units than the first representation of the same shape",
           "each solid is converted with the units of the representation that holds it. The "
           "part reports the units of the first");
    }
    for (Inst s : rep.solids) {
      if (cancelled_ || limit_reported_) {
        reported(s);
        continue;
      }
      if (!solids_read_.insert(s).second) {
        diag(Severity::Warning, "step.shared_solid", s,
             label(s) + " is an item of more than one representation",
             "it is read once, with the units of the first representation that holds it");
        continue;
      }
      solid(s);
    }
    use(rep.inst);
  }
  part_ = nullptr;
  ctx_ = nullptr;
  if (part.model.solids.empty()) return;
  group.part = static_cast<std::int32_t>(out_.parts.size());
  out_.parts.push_back(std::move(part));
}
```
<!-- context:end -->

## Connections
- [[dot-context_of()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-solid()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity