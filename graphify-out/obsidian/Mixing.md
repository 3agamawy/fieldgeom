---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 362"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_362
---

# Mixing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Mixing` · in [[frames.h]] · [include/fieldgeom/process/frames.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:89)

```cpp
// What to do with a point that is not in the field's frame.
enum class Mixing : std::uint8_t {
  Refuse,  // answer nothing and say which two frames were mixed
  Move,    // move the point into the field's frame first
};
```
<!-- context:end -->

## Connections
- [[Move_7]] - `case_of` [EXTRACTED]
- [[Refuse]] - `case_of` [EXTRACTED]
- [[frames.h]] - `contains` [EXTRACTED]
- [[probe()_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_362