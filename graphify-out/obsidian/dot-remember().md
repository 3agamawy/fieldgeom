---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 52"
location: "L243"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_52
---

# .remember()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::remember` · in [[reader_impl.h]] · [src/step/reader_impl.h:243](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:243)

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
- [[Readercurve_at()]] - `calls` [EXTRACTED]
- [[Readeredge()]] - `calls` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]
- [[Readervertex()]] - `calls` [EXTRACTED]
- [[uint32_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_52