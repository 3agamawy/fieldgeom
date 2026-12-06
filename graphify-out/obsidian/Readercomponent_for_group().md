---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L462"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Reader::component_for_group()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::component_for_group` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:462](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:462)

```cpp
// The component that stands for a shape: its first product's, or one made for the shape alone.
std::uint32_t Reader::component_for_group(std::uint32_t g) {
  Group& group = groups_[g];
  if (group.component >= 0) return static_cast<std::uint32_t>(group.component);
  if (!group.products.empty()) return component_for_product(group.products[0]);
  const auto index = static_cast<std::uint32_t>(out_.assembly.components.size());
  io::Component c;
  c.part = group.part;
  c.source = src(reps_[group.reps[0]].inst);
  out_.assembly.components.push_back(std::move(c));
  component_group_.push_back(g);
  group.component = static_cast<std::int32_t>(index);
  for (std::uint32_t k : group.reps) use(reps_[k].inst);
  return index;
}
```
<!-- context:end -->

## Connections
- [[dot-component_for_product()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity