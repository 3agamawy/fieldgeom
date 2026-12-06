---
source_file: "src/step/schema.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# RawClass

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::RawClass` · in [[schema.cpp]] · [src/step/schema.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:22)

```cpp
struct RawClass {
  std::string_view pattern;
  Role role;
  std::string_view label;
};
```
<!-- context:end -->

## Connections
- [[Role]] - `references` [EXTRACTED]
- [[label_1]] - `defines` [EXTRACTED]
- [[pattern]] - `defines` [EXTRACTED]
- [[role_5]] - `defines` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan