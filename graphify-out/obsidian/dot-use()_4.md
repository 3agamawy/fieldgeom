---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:185](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:185)

```cpp
  void use(const std::size_t* found, std::size_t first_face, Plate& p) {
    for (std::size_t i = 0; i < 4; ++i) {
      group_[found[i]].used = true;
      p.faces[first_face + i] = {group_[found[i]].leaf, 0};
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[dot-slot()]] - `calls` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[size_t_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293