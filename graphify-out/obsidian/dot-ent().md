---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Exchange-File Records"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .ent()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::ent` · in [[reader_impl.h]] · [src/step/reader_impl.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:111)

```cpp
  Ent ent(const Record& r) const { return name_ent_[r.type]; }
```
<!-- context:end -->

## Connections
- [[Ent]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[ReaderReader()]] - `calls` [INFERRED]
- [[Readerget()]] - `calls` [EXTRACTED]
- [[Readeris()]] - `calls` [EXTRACTED]
- [[Record]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records