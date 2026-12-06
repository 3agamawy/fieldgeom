---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Reader Core"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Core
---

# .id()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::id` · in [[reader_impl.h]] · [src/step/reader_impl.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:111)

```cpp
  // --- instances and values (reader.cpp) -------------------------------------------------------
  std::uint64_t id(Inst i) const { return file_.instances[i].id; }
```
<!-- context:end -->

## Connections
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[uint64_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Core