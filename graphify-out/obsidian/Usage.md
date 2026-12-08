---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 52"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_52
---

# Usage

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Usage` · in [[reader_impl.h]] · [src/step/reader_impl.h:104](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:104)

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
- [[parent_3]] - `defines` [EXTRACTED]
- [[placed_10]] - `defines` [EXTRACTED]
- [[uint32_t_43]] - `references` [EXTRACTED]
- [[valid_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_52