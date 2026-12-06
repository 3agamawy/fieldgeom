---
source_file: "src/step/schema.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Schema::get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`Schema::get` · in [[schema.cpp]] · [src/step/schema.cpp:69](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:69)

```cpp
const Schema& Schema::get() {
  static const Schema schema;
  return schema;
}
```
<!-- context:end -->

## Connections
- [[Schema]] - `references` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan