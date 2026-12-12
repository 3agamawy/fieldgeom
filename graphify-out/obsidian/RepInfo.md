---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 52"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_52
---

# RepInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::RepInfo` · in [[reader_impl.h]] · [src/step/reader_impl.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:79)

```cpp
  struct RepInfo {
    Inst inst = kNoInst;
    std::uint32_t group = 0;
    Inst usage = kNoInst;  // the usage of a product whose placement this representation carries
    std::vector<Inst> solids;
    std::vector<Inst> mapped;
  };
```
<!-- context:end -->

## Connections
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `contains` [EXTRACTED]
- [[Readerresolve_mapped()]] - `references` [EXTRACTED]
- [[Readerscan_items()]] - `references` [EXTRACTED]
- [[group_5]] - `defines` [EXTRACTED]
- [[inst]] - `defines` [EXTRACTED]
- [[mapped_1]] - `defines` [EXTRACTED]
- [[solids_10]] - `defines` [EXTRACTED]
- [[uint32_t_94]] - `references` [EXTRACTED]
- [[usage_1]] - `defines` [EXTRACTED]
- [[vector_132]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_52