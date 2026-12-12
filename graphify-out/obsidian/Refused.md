---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 467"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_467
---

# Refused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Refused` · in [[curves.h]] · [src/boundary/curves.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:24)

```cpp
// Thrown where the numbers cannot tell. Caught in build(), which then gives no table.
struct Refused {
  std::string why;
};
```
<!-- context:end -->

## Connections
- [[curves.h]] - `contains` [EXTRACTED]
- [[string_123]] - `references` [EXTRACTED]
- [[why_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_467