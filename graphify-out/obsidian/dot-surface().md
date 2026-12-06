---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Diagnostic Record"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface` · in [[reader_impl.h]] · [src/step/reader_impl.h:157](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:157)

```cpp
  std::uint32_t curve(Inst edge);    // the curve of an edge: always an index into model.curves
  std::uint32_t surface(Inst face);  // the surface of a face: always an index into model.surfaces
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record