---
source_file: "src/step/reader.cpp"
type: "code"
community: "Reader Main Pass"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Main_Pass
---

# attrs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:100)

```cpp
const Attrs& attrs() {
  static const Attrs a;
  return a;
}
```
<!-- context:end -->

## Connections
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Main_Pass