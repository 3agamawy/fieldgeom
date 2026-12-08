---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L537"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:537](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:537)

```cpp
  std::uint32_t from(const Half& h) const {
    return use_of(h).forward ? edges_[h.edge].c0 : edges_[h.edge].c1;
  }
```
<!-- context:end -->

## Connections
- [[dot-join()_2]] - `calls` [EXTRACTED]
- [[dot-use_of()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Half]] - `references` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20