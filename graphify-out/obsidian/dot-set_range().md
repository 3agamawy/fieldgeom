---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Geometry Reader"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# .set_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::set_range` · in [[reader_impl.h]] · [src/step/reader_impl.h:170](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:170)

```cpp
  // --- topology (reader_topology.cpp) ----------------------------------------------------------
  std::uint32_t vertex(Inst v);  // an index into model.vertices, or kFailed
  std::uint32_t edge(Inst e);    // an index into model.edges, or kFailed
  void set_range(brep::Edge& e, Inst inst);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader