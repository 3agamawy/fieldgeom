---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Assembly Representation Mapping"
location: "L232"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# .remember()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::remember` · in [[reader_impl.h]] · [src/step/reader_impl.h:232](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:232)

```cpp
  void remember(Inst i, char as, std::uint32_t index) {
    built_[i] = index;
    built_stamp_[i] = stamp_;
    built_as_[i] = as;
  }
```
<!-- context:end -->

## Connections
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readercurve()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]
- [[uint32_t_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping