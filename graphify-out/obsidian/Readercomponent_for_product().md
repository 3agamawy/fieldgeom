---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L438"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Reader::component_for_product()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::component_for_product` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:438](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:438)

```cpp
std::uint32_t Reader::component_for_product(Inst pd) {
  if (const auto it = component_of_product_.find(pd); it != component_of_product_.end()) {
    return it->second;
  }
  const auto index = static_cast<std::uint32_t>(out_.assembly.components.size());
  io::Component c;
  c.name = product_name(pd);
  c.source = src(pd);
  std::uint32_t g = kNoGroup;
  if (const auto found = group_of_product_.find(pd); found != group_of_product_.end()) {
    g = found->second;
    Group& group = groups_[g];
    c.part = group.part;
    if (group.component < 0) group.component = static_cast<std::int32_t>(index);
    for (std::uint32_t k : group.reps) use(reps_[k].inst);
  }
  out_.assembly.components.push_back(std::move(c));
  component_group_.push_back(g);
  component_of_product_.emplace(pd, index);
  use(pd);
  return index;
}
```
<!-- context:end -->

## Connections
- [[dot-product_name()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity