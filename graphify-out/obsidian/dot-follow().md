---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 109"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# .follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::follow` · in [[reader_impl.h]] · [src/step/reader_impl.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:140)

```cpp
  // Follows the reference in attribute `a` of `from`. When there is none it reports why and
  // returns kNoInst.
  Inst follow(Inst from, Attr a, std::string_view effect);
```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]
- [[Readercurve()]] - `calls` [EXTRACTED]
- [[Readercurve_at()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readerframe()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `calls` [EXTRACTED]
- [[Readerproduct_name()]] - `calls` [EXTRACTED]
- [[Readerresolve_mapped()]] - `calls` [EXTRACTED]
- [[Readerresolve_usage()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersolid()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readerswept()]] - `calls` [EXTRACTED]
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109