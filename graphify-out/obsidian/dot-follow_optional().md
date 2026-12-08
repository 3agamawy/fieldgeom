---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 261"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_261
---

# .follow_optional()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::follow_optional` · in [[reader_impl.h]] · [src/step/reader_impl.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:140)

```cpp
  // The same for an attribute that may be left out: no report then.
  Inst follow_optional(Inst from, Attr a, std::string_view effect);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readerfollow()]] - `calls` [EXTRACTED]
- [[Readerframe()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_261