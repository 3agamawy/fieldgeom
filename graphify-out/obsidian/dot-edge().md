---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Diagnostic Record"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::edge` · in [[reader_impl.h]] · [src/step/reader_impl.h:169](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:169)

```cpp
  // --- topology (reader_topology.cpp) ----------------------------------------------------------
  std::uint32_t vertex(Inst v);  // an index into model.vertices, or kFailed
  std::uint32_t edge(Inst e);    // an index into model.edges, or kFailed
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record