---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L535"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::not_a_representation()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::not_a_representation` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:535](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:535)

```cpp
void Reader::not_a_representation(Inst i, std::string_view effect) {
  if (role(i) == Role::Unknown) {
    diag(Severity::Warning, "step.unknown_type", i,
         label(i) + ", of a type this reader does not know, stands where a shape is needed",
         std::string(effect));
  } else {
    diag(Severity::Error, "step.unexpected_type", i,
         label(i) + " stands where the representation of a shape is needed", std::string(effect));
  }
  reported(i);
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[string_view_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan