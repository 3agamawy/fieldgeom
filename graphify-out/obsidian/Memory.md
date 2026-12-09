---
source_file: "include/fieldgeom/boundary/table.h"
type: "code"
community: "Community 282"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_282
---

# Memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Memory` · in [[table.h]] · [include/fieldgeom/boundary/table.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/boundary/table.h:35)

```cpp
// What the last call worked out and the next one can use again: where two surfaces meet, and where
// a curve passes through a third. For the versions of one design. Calls that share one take turns.
class Memory {
 public:
  Memory();
  ~Memory();
  struct Impl;
  Impl& impl() { return *impl_; }

 private:
  std::unique_ptr<Impl> impl_;
};
```
<!-- context:end -->

## Connections
- [[dot-impl()]] - `method` [EXTRACTED]
- [[Impl_3]] - `references` [EXTRACTED]
- [[table.h]] - `contains` [EXTRACTED]
- [[unique_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_282