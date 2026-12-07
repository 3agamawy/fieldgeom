---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L493"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .put_word()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:493](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:493)

```cpp
  void put_word(std::uint32_t w) {
    float f;
    std::memcpy(&f, &w, 4);
    words.push_back(f);
  }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[dot-head()]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89