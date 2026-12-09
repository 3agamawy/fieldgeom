---
source_file: "src/step/reader.cpp"
type: "code"
community: "Community 266"
location: "L655"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_266
---

# make_importer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:655](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:655)

```cpp
std::unique_ptr<io::Importer> make_importer() { return std::make_unique<StepImporter>(); }
```
<!-- context:end -->

## Connections
- [[Importer]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_266