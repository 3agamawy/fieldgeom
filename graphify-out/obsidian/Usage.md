---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Assembly Representation Mapping"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Usage

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Usage` · in [[reader_impl.h]] · [src/step/reader_impl.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:103)

```cpp
  struct Usage {
    std::uint32_t parent = 0;  // components
    std::uint32_t child = 0;
    bool valid = false;
    bool placed = false;
  };
```
<!-- context:end -->

## Connections
- [[Reader]] - `contains` [EXTRACTED]
- [[child_2]] - `defines` [EXTRACTED]
- [[parent_2]] - `defines` [EXTRACTED]
- [[placed_2]] - `defines` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]
- [[valid]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping