---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L373"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# NoVote

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::NoVote` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:373](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:373)

```cpp
// Who is asked about a face whose trim float32 cannot decide: nobody.
struct NoVote {
  FG_HD int operator()(std::uint32_t) const { return kUnsure; }
};
```
<!-- context:end -->

## Connections
- [[dot-operator()()_7]] - `method` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86