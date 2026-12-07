---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 231"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_231
---

# State

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::State` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:89)

```cpp
enum State : std::uint32_t { kCertified = 0, kUnknown = 1, kAskReference = 2, kSideOpen = 3 };
```
<!-- context:end -->

## Connections
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[kAskReference]] - `case_of` [EXTRACTED]
- [[kCertified]] - `case_of` [EXTRACTED]
- [[kSideOpen]] - `case_of` [EXTRACTED]
- [[kUnknown]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_231