---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 185"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# grown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:26)

```cpp
Box3 grown(const Box3& b, double by) { return {b.lo - Vec3{by, by, by}, b.hi + Vec3{by, by, by}}; }
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[add_line()]] - `calls` [EXTRACTED]
- [[add_round()]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185