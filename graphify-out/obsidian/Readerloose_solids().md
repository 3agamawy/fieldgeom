---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L403"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::loose_solids()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::loose_solids` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:403](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:403)

```cpp
// Solids that no representation lists. Returns the index of the part made for them, or -1.
std::int32_t Reader::loose_solids(const std::vector<Inst>& solids) {
  io::Part part;
  part_ = &part;
  ctx_ = &no_context_;
  ++stamp_;
  for (Inst s : solids) {
    if (state_[s] != State::Unseen || role(s) != Role::Known) continue;
    if (cancelled_ || limit_reported_) {
      reported(s);
      continue;
    }
    diag(Severity::Warning, "step.solid_without_representation", s,
         label(s) + " is not an item of any representation of a shape that this reader reads",
         "it is read as a part of its own, in millimetres: no units are tied to it");
    solid(s);
  }
  part_ = nullptr;
  ctx_ = nullptr;
  if (part.model.solids.empty()) return -1;
  out_.parts.push_back(std::move(part));
  return static_cast<std::int32_t>(out_.parts.size() - 1);
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-solid()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[int32_t]] - `references` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[vector_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan