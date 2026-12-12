---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 77"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_77
---

# .usable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:174)

```cpp
  // A use that can be followed: its component was finished before the one that uses it.
  bool usable(std::uint32_t user, const io::Occurrence& o) const {
    return o.component < rank_.size() && rank_[o.component] < rank_[user];
  }
```
<!-- context:end -->

## Connections
- [[dot-component()]] - `calls` [EXTRACTED]
- [[dot-count()_3]] - `calls` [EXTRACTED]
- [[Builder_4]] - `method` [EXTRACTED]
- [[Occurrence]] - `references` [EXTRACTED]
- [[uint32_t_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_77