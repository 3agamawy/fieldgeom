---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L511"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Reader::resolve_mapped()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::resolve_mapped` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:511](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:511)

```cpp
void Reader::resolve_mapped(Inst item, const RepInfo& rep) {
  constexpr std::string_view effect = "what this item places is left out";
  Mapped m;
  m.item = item;
  m.rep = rep.inst;
  m.parent_group = rep.group;
  m.map = follow(item, a_.mapping_source, effect);
  if (m.map != kNoInst) {
    m.mapped_rep = follow(m.map, a_.mapped_representation, effect);
    m.origin = m.mapped_rep == kNoInst ? kNoInst : follow(m.map, a_.mapping_origin, effect);
    if (m.origin != kNoInst) {
      if (const auto k = rep_index_.find(m.mapped_rep); k != rep_index_.end()) {
        m.child_group = reps_[k->second].group;
      } else {
        not_a_representation(m.mapped_rep, effect);
      }
    }
    if (m.child_group == kNoGroup) unusable(item, a_.mapping_source, m.map, effect);
  }
  m.done = m.child_group == kNoGroup;
  mapped_index_.emplace(item, static_cast<std::uint32_t>(mapped_.size()));
  mapped_.push_back(m);
}
```
<!-- context:end -->

## Connections
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-not_a_representation()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[RepInfo]] - `references` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping