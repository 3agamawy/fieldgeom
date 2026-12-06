---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .reported()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::reported` · in [[reader_impl.h]] · [src/step/reader_impl.h:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:133)

```cpp
  void reported(Inst i) { state_[i] = State::Reported; }
```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]
- [[Readerbuild_part()]] - `calls` [EXTRACTED]
- [[Readercurve()]] - `calls` [EXTRACTED]
- [[Readerdirection3()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]
- [[Readerfollow()]] - `calls` [EXTRACTED]
- [[Readerfollow_item()]] - `calls` [EXTRACTED]
- [[Readerfollow_optional()]] - `calls` [EXTRACTED]
- [[Readerframe()]] - `calls` [EXTRACTED]
- [[Readerloose_solids()]] - `calls` [EXTRACTED]
- [[Readernot_a_representation()]] - `calls` [EXTRACTED]
- [[Readerplacement_frame()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `calls` [EXTRACTED]
- [[Readerpoint3()]] - `calls` [EXTRACTED]
- [[Readerremove_cycles()]] - `calls` [EXTRACTED]
- [[Readerresolve_usage()]] - `calls` [EXTRACTED]
- [[Readerscan_items()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[Readerunusable()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan