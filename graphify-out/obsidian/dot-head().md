---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L498"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .head()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:498](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:498)

```cpp
  void head(std::uint32_t kind, std::uint32_t flags, std::uint32_t votes, std::uint32_t face) {
    put_word(kind | flags << 4 | votes << 16);
    put_word(face);
    ++count;
  }
```
<!-- context:end -->

## Connections
- [[dot-box()_1]] - `calls` [EXTRACTED]
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[dot-put_word()]] - `calls` [EXTRACTED]
- [[dot-write()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89