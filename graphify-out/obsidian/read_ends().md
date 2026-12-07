---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# read_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:91](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:91)

```cpp
// Reads the two ends of a stretch that is not closed. An end too close to the plane to tell its
// side is written to `unsure`. Returns how many were written.
int read_ends(const IVec3& p0, const IVec3& p1, const Path& path, Ends& ends, IVec3* unsure) {
  ends.p0 = p0;
  ends.p1 = p1;
  ends.g0 = dot(ends.p0 - path.a, path.m);
  ends.g1 = dot(ends.p1 - path.a, path.m);
  bool unsure0 = false;
  bool unsure1 = false;
  const bool up0 = above(ends.g0, unsure0);
  const bool up1 = above(ends.g1, unsure1);
  ends.parity = up0 != up1 ? 1 : 0;
  int written = 0;
  if (unsure0) {
    unsure[written++] = ends.p0;
  }
  if (unsure1) {
    unsure[written++] = ends.p1;
  }
  return written;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[Ends_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[above()]] - `calls` [EXTRACTED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[cross_pieces()]] - `calls` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[read_ends()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232