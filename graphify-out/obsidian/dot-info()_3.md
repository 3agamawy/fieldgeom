---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L603"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .info()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:603](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:603)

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

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records