---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# cross_pieces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:166)

```cpp
// The crossings of an edge on a B-spline curve, a hyperbola or a parabola.
//
// Each piece is counted as an edge of its own, from joint to joint. A joint is put on one side
// of the plane, the same for the two pieces that meet there, as a vertex is for the two edges
// that meet at it. So a crossing at a joint, which both pieces report, is counted once, and
// whatever a piece's ends still ask for is looked for next to that piece only. (Counting the
// whole edge at once left a crossing at a joint, reported once as certain and once as not,
// beside a far one that was not certain either, and then nothing could be decided: A9.)
bool cross_pieces(const FaceSet::Data& d, const PEdge& e, const Path& path, int& count) {
  const PieceCurve& curve = d.curves[e.pieces];
  const IVec3 first(d.vertices[e.v0].point);
  const IVec3 last(d.vertices[e.v1].point);
  thread_local std::vector<Crossing> found;
  thread_local std::vector<IVec3> unsure;
  // A curve whose box is clear of the plane does not meet it. Only its ends, which may stand
  // off the curve by the file's tolerance, can still ask for a crossing.
  const Interval side = dot(IVec3(curve.box) - path.a, path.m);
  if (side.lo() > 0.0 || side.hi() < 0.0) {
    Ends ends;
    IVec3 room[4];
    const int written = read_ends(first, last, path, ends, room);
    return settle(d, path, ends, false, 0, room, written, count);
  }
  crossings(curve, path.a, path.m, found);
  const auto pieces = static_cast<std::uint32_t>(curve.pieces.size());
  std::size_t next = 0;
  IVec3 start = first;
  for (std::uint32_t k = 0; k < pieces; ++k) {
    const IVec3 end = k + 1 < pieces ? point_at(curve, k + 1, Interval(0.0)) : last;
    Ends ends;
    unsure.resize(2);
    unsure.resize(static_cast<std::size_t>(read_ends(start, end, path, ends, unsure.data())));
    int certain = 0;
    for (; next < found.size() && found[next].piece == k; ++next) {
      const Crossing& place = found[next];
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
    const std::size_t unsure_count = unsure.size();
    unsure.resize(unsure_count + 2);
    if (!settle(d, path, ends, false, certain, unsure.data(), static_cast<int>(unsure_count),
                count)) {
      return false;
    }
    start = end;
  }
  return true;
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
- [[dot()_3]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [EXTRACTED]
- [[point_at()_2]] - `calls` [INFERRED]
- [[read_ends()]] - `calls` [EXTRACTED]
- [[settle()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232