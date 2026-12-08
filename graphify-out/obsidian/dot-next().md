---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# .next()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Memory::Impl::Kept::next` · in [[table.cpp]] · [src/boundary/table.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:41)

```cpp
    void next() {
      before = std::move(now);
      now.clear();
    }
```
<!-- context:end -->

## Connections
- [[Kept]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278