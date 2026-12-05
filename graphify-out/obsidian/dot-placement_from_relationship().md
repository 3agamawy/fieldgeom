---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Reader Core"
location: "L187"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Core
---

# .placement_from_relationship()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placement_from_relationship` · in [[reader_impl.h]] · [src/step/reader_impl.h:187](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:187)

```cpp
  bool placement_from_relationship(Inst rr, std::uint32_t child_group, std::uint32_t parent_group,
                                   Transform& t, std::uint32_t& child_rep_group);
```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Core