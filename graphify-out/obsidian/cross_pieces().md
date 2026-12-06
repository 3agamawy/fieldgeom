---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 25"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# cross_pieces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:154)

```cpp
// The crossings of an edge on a B-spline curve, a hyperbola or a parabola.
bool cross_pieces(const FaceSet::Data& d, const PEdge& e, const Path& path, int& count) {
  const PieceCurve& curve = d.curves[e.pieces];
  const bool closed = e.v0 == e.v1;
  thread_local std::vector<Crossing> found;
  thread_local std::vector<IVec3> unsure;
  unsure.resize(2);
  Ends ends;
  std::size_t unsure_count = 0;
  if (!closed) {
    unsure_count = static_cast<std::size_t>(read_ends(d, e, path, ends, unsure.data()));
  }
  unsure.resize(unsure_count);
  found.clear();
  // A curve whose box is clear of the plane does not meet it.
  const Interval side = dot(IVec3(curve.box) - path.a, path.m);
  if (!(side.lo() > 0.0 || side.hi() < 0.0)) {
    crossings(curve, path.a, path.m, found);
  }
  int certain = 0;
  for (const Crossing& place : found) {
    if (!place.certain) {
      unsure.push_back(place.at);
      continue;
    }
    ++certain;
    const Tri t = on_path(path, place.at);
    if (t == Tri::Maybe) {
      return false;
    }
    count += t == Tri::Yes ? 1 : 0;
  }
  unsure_count = unsure.size();
  unsure.resize(unsure_count + 2);
  return settle(d, path, ends, closed, certain, unsure.data(), static_cast<int>(unsure_count),
                count);
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[crossings()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [EXTRACTED]
- [[read_ends()]] - `calls` [EXTRACTED]
- [[settle()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25