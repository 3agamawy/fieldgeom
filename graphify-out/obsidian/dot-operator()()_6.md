---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L470"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:470](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:470)

```cpp
  const char* operator()(const char* why) const {
    out.xyz.resize(points);
    out.w.resize(points);
    out.pieces.resize(pieces);
    out.box = box;
    return why;
  }
```
<!-- context:end -->

## Connections
- [[Undo]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6