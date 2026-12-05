---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Topology Reader"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Topology_Reader
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface` · in [[reader_impl.h]] · [src/step/reader_impl.h:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:156)

```cpp
  std::uint32_t curve(Inst edge);    // the curve of an edge: always an index into model.curves
  std::uint32_t surface(Inst face);  // the surface of a face: always an index into model.surfaces
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Topology_Reader