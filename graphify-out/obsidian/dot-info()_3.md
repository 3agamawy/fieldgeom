---
source_file: "src/step/reader.cpp"
type: "code"
community: "Community 201"
location: "L619"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# .info()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:619](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:619)

```cpp
  io::ImporterInfo info() const override { return {"STEP", {"stp", "step", "p21"}, "1"}; }
```
<!-- context:end -->

## Connections
- [[ImporterInfo]] - `references` [EXTRACTED]
- [[ReaderReader()]] - `calls` [EXTRACTED]
- [[Readerlabel()]] - `calls` [EXTRACTED]
- [[Readersrc()]] - `calls` [EXTRACTED]
- [[StepImporter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201