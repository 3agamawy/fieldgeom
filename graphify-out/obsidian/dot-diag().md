---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 284"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# .diag()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::diag` · in [[reader_impl.h]] · [src/step/reader_impl.h:132](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:132)

```cpp
  std::string label(Inst i) const;      // "ADVANCED_FACE #12"
  SourceRef src(Inst i) const;          // for the model: id and a type name in static storage
  void diag(Severity s, std::string_view code, Inst i, std::string message, std::string effect);
```
<!-- context:end -->

## Connections
- [[dot-account()]] - `calls` [EXTRACTED]
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]
- [[Readerbuild_part()]] - `calls` [EXTRACTED]
- [[Readercontext_of()]] - `calls` [EXTRACTED]
- [[Readercurve_at()]] - `calls` [EXTRACTED]
- [[Readerdirection3()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]
- [[Readerfollow()]] - `calls` [EXTRACTED]
- [[Readerfollow_item()]] - `calls` [EXTRACTED]
- [[Readerfollow_optional()]] - `calls` [EXTRACTED]
- [[Readerframe()]] - `calls` [EXTRACTED]
- [[Readerknots_of()]] - `calls` [EXTRACTED]
- [[Readerloose_solids()]] - `calls` [EXTRACTED]
- [[Readernot_a_representation()]] - `calls` [EXTRACTED]
- [[Readerplacement_frame()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `calls` [EXTRACTED]
- [[Readerpoint3()]] - `calls` [EXTRACTED]
- [[Readerremove_cycles()]] - `calls` [EXTRACTED]
- [[Readerresolve_usage()]] - `calls` [EXTRACTED]
- [[Readerscan_items()]] - `calls` [EXTRACTED]
- [[Readerset_range()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readerspline()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readersurface_box()]] - `calls` [EXTRACTED]
- [[Readerswept()]] - `calls` [EXTRACTED]
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[Readerunusable()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284