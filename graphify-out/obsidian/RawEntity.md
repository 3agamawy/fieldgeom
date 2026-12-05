---
source_file: "src/step/schema.cpp"
type: "code"
community: "Raw Entity"
location: "L9"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Raw_Entity
---

# RawEntity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.cpp]] · [src/step/schema.cpp:9](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:9)

```cpp
struct RawEntity {
  const char* name;
  const char* supers;
  const char* attrs;
};
```
<!-- context:end -->

## Connections
- [[attrs_1]] - `defines` [EXTRACTED]
- [[name_4]] - `defines` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[supers]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Raw_Entity