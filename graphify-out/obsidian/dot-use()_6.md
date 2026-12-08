---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 152"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# .use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::use` · in [[reader_impl.h]] · [src/step/reader_impl.h:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:133)

```cpp
  void use(Inst i) {
    if (state_[i] == State::Unseen) state_[i] = State::Used;
  }
```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readeradopt()]] - `calls` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]
- [[Readerbuild_part()]] - `calls` [EXTRACTED]
- [[Readercomponent_for_group()]] - `calls` [EXTRACTED]
- [[Readercomponent_for_product()]] - `calls` [EXTRACTED]
- [[Readercontext_of()]] - `calls` [EXTRACTED]
- [[Readercurve_at()]] - `calls` [EXTRACTED]
- [[Readerdirection3()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]
- [[Readerframe()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `calls` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `calls` [EXTRACTED]
- [[Readerpoint3()]] - `calls` [EXTRACTED]
- [[Readerproduct_name()]] - `calls` [EXTRACTED]
- [[Readerresolve_usage()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersolid()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readerswept()]] - `calls` [EXTRACTED]
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152