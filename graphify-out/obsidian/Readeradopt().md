---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L478"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Reader::adopt()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::adopt` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:478](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:478)

```cpp
// A product without a shape of its own takes the shape that its placement puts in its place.
void Reader::adopt(std::uint32_t component, std::uint32_t g) {
  if (g == kNoGroup || component_group_[component] != kNoGroup) return;
  Group& group = groups_[g];
  if (group.component >= 0 || !group.products.empty()) return;
  component_group_[component] = g;
  group.component = static_cast<std::int32_t>(component);
  out_.assembly.components[component].part = group.part;
  for (std::uint32_t k : group.reps) use(reps_[k].inst);
}
```
<!-- context:end -->

## Connections
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity