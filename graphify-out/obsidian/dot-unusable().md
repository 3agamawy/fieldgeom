---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Assembly Reader"
location: "L142"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# .unusable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::unusable` · in [[reader_impl.h]] · [src/step/reader_impl.h:142](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:142)

```cpp
  void unusable(Inst i, Attr a, Inst because, std::string_view effect);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readercurve()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readerframe()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `calls` [EXTRACTED]
- [[Readerresolve_mapped()]] - `calls` [EXTRACTED]
- [[Readerresolve_usage()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersolid()]] - `calls` [EXTRACTED]
- [[Readerspline()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readersurface_box()]] - `calls` [EXTRACTED]
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader