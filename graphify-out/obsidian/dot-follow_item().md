---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .follow_item()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::follow_item` · in [[reader_impl.h]] · [src/step/reader_impl.h:141](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:141)

```cpp
  // The same for one element of a list attribute.
  Inst follow_item(Inst from, Attr a, const Value& v, std::string_view effect);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]
- [[Readerscan_items()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersolid()]] - `calls` [EXTRACTED]
- [[Readerspline()]] - `calls` [EXTRACTED]
- [[Readersurface_box()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan