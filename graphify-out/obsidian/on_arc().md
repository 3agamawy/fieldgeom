---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# on_arc()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:37)

```cpp
// Is a point of an arc's circle between the arc's two ends? The arc turns about the plane's
// normal, by less than half a turn.
Tri on_arc(const Path& p, const IVec3& v) {
  return both(positive(dot(p.m, cross(p.d, v))), positive(dot(p.m, cross(v, p.u))));
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[both()_1]] - `calls` [INFERRED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_3]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [EXTRACTED]
- [[positive()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232