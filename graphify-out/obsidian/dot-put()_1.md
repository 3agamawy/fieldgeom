---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:394](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:394)

```cpp
  void put(const f::Step& s, const Shape& shape = {}, std::uint32_t from = 0) {
    out_.steps.push_back(s);
    out_.shapes.push_back(shape);
    out_.from.push_back(from);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_10]] - `calls` [EXTRACTED]
- [[dot-join()_1]] - `calls` [EXTRACTED]
- [[dot-leaf()_2]] - `calls` [EXTRACTED]
- [[Maker]] - `method` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342