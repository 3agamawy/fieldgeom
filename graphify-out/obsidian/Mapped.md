---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 52"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_52
---

# Mapped

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Mapped` · in [[reader_impl.h]] · [src/step/reader_impl.h:96](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:96)

```cpp
  // A mapped item: one representation placed inside another.
  struct Mapped {
    Inst item = kNoInst;
    Inst rep = kNoInst;         // the first representation that lists it
    Inst map = kNoInst;         // its REPRESENTATION_MAP
    Inst mapped_rep = kNoInst;  // the representation it places
    Inst origin = kNoInst;
    std::uint32_t parent_group = kNoGroup;
    std::uint32_t child_group = kNoGroup;
    bool done = false;
  };
```
<!-- context:end -->

## Connections
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `defines` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `references` [EXTRACTED]
- [[child_group]] - `defines` [EXTRACTED]
- [[done_3]] - `defines` [EXTRACTED]
- [[item_1]] - `defines` [EXTRACTED]
- [[map_18]] - `defines` [EXTRACTED]
- [[mapped_rep]] - `defines` [EXTRACTED]
- [[origin_6]] - `defines` [EXTRACTED]
- [[parent_group]] - `defines` [EXTRACTED]
- [[rep]] - `defines` [EXTRACTED]
- [[uint32_t_94]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_52