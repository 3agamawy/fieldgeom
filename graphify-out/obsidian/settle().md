---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:120](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:120)

```cpp
// What the ends of an edge still ask for after its `certain` crossings: it lies at the places
// that could not be told apart from an end or from a place where the curve only touches the
// plane, and counts only when all of those are on the same side of the path's own ends. `unsure`
// has room for two more places. False: cannot tell.
bool settle(const FaceSet::Data& d, const Path& path, const Ends& ends, bool closed, int certain,
            IVec3* unsure, int unsure_count, int& count) {
  const int extra = (ends.parity + certain) & 1;
  if (unsure_count == 0) {
    if (extra == 0) {
      return true;
    }
    if (closed) {
      return false;
    }
    // The ends ask for a crossing that the curve does not have: at one end the curve stops on
    // the other side of the plane than its vertex, which a file's tolerance allows. The crossing
    // is at that end.
    const double near = 4.0 * d.info.tolerance + d.slack;
    if (abs(ends.g0).lo() <= near) {
      unsure[unsure_count++] = ends.p0;
    }
    if (abs(ends.g1).lo() <= near) {
      unsure[unsure_count++] = ends.p1;
    }
    if (unsure_count == 0) {
      unsure[unsure_count++] = ends.p0;
      unsure[unsure_count++] = ends.p1;
    }
  }
  const Tri first = on_path(path, unsure[0]);
  if (first == Tri::Maybe) {
    return false;
  }
  for (int i = 1; i < unsure_count; ++i) {
    if (on_path(path, unsure[i]) != first) {
      return false;
    }
  }
  count += first == Tri::Yes ? extra : 0;
  return true;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[Ends_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[cross_pieces()]] - `calls` [EXTRACTED]
- [[on_path()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232