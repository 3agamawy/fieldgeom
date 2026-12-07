---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 120"
location: "L943"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# Task

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:943](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:943)

```cpp
// Builds one part of the octree into arrays of its own.
class Task {
 public:
  explicit Task(const Shared& s) : s_(s), d_(s.d), encoder_(s) {}

  std::vector<std::uint32_t> nodes;
  std::vector<brick::Cell> cells;
  std::vector<float> words;
  std::uint32_t most_cells = 0;

  static double corner(double half, double reach) {
    return half * 1.7320508075688772 * (1.0 + 1e-9) + 1e-12 * (1.0 + reach);
  }

  // What of `from` can be nearest to a point of the cell. `moved`: how far the centre is from
  // the centre `from` was made for.
  void narrow(const Vec3& c, double half, double moved, const Lists& from, Lists& to) {
    const double H = corner(half, d_.reach);
    double U = from.upper + moved;
    to.faces.clear();
    to.edges.clear();
    to.dark.clear();
    to.side = from.side;
    edges_.clear();
    faces_.clear();
    for (const std::uint32_t index : from.edges) {
      if (box_distance(d_.edges[index].box, c) > U + 2.0 * H) {
        continue;
      }
      const Nearest n = nearest_on(d_, d_.edges[index], c);
      U = std::min(U, n.distance.hi());
      edges_.push_back({n.distance.lo(), index, n.point.mid()});
      anchors_.offer(n.distance.hi(), n.point.mid());
    }
    for (const FaceRef& ref : from.faces) {
      const PFace& f = d_.faces[ref.face];
      Seen seen;
      seen.ref = ref;
      seen.foot = foot(f.g, c);
      seen.lower = std::max(seen.foot.distance.lo(), box_distance(f.box, c));
      if (seen.lower > U + 2.0 * H) {
        continue;
      }
      seen.in = ref.in ? Tri::Yes : in_trim(d_, f, seen.foot.point);
      if (seen.in == Tri::Yes) {
        U = std::min(U, seen.foot.distance.hi());
        anchors_.offer(seen.foot.distance.hi(), seen.foot.point.mid());
      }
      faces_.push_back(seen);
    }
    const double pad = 1e-9 * (1.0 + d_.reach);
    const double T = U + 2.0 * H + pad;
    to.upper = U;
    // The margin covers the rounding of both sides, and how far apart the points of one corner are.
    to.corners.start(c, half * (1.0 + 1e-9));
    to.corners.measure(anchors_, 10.0 * (pad + kSame));
    anchors_.count = 0;
    double lowest = kInf;
    for (Seen& seen : faces_) {
      if (seen.lower > T) {
        continue;
      }
      const PFace& f = d_.faces[seen.ref.face];
      lowest = std::min(lowest, seen.lower);
      if (to.corners.beats(c, f.box) || to.corners.beats(c, f.g, seen.foot.point.mid())) {
        continue;
      }
      if (!seen.ref.in) {
        const double clear = spread(f.g, c, H) + 2.0 * d_.info.tolerance + pad;
        if (f.trim.empty()) {
          seen.ref.in = true;
        } else if (clear < kInf && seen.in != Tri::Maybe) {
          const Vec3 q = seen.foot.point.mid();
          const bool same = for_edges(
              d_.edges, f, [&](const Box3& b) { return box_distance(b, q) > clear; },
              [&](std::uint32_t i) {
                return nearest_on(d_, d_.edges[f.trim[i].edge], q).distance.lo() > clear;
              });
          if (same && seen.in == Tri::No) {
            continue;
```
*… 117 more lines: [src/brep/bricks_build.cpp:942-1138](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:942)*
<!-- context:end -->

## Connections
- [[dot-Task()]] - `method` [EXTRACTED]
- [[dot-child()]] - `method` [EXTRACTED]
- [[dot-corner()]] - `method` [EXTRACTED]
- [[dot-narrow()]] - `method` [EXTRACTED]
- [[dot-visit()]] - `method` [EXTRACTED]
- [[Anchors]] - `references` [EXTRACTED]
- [[Cell_2]] - `references` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Encoder]] - `references` [EXTRACTED]
- [[Kept]] - `contains` [EXTRACTED]
- [[Ordered]] - `contains` [EXTRACTED]
- [[Seen_2]] - `contains` [EXTRACTED]
- [[Shared]] - `references` [EXTRACTED]
- [[anchors_]] - `defines` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[cells_1]] - `defines` [EXTRACTED]
- [[edges_]] - `defines` [EXTRACTED]
- [[encoder_]] - `defines` [EXTRACTED]
- [[faces_]] - `defines` [EXTRACTED]
- [[most_cells]] - `defines` [EXTRACTED]
- [[nodes]] - `defines` [EXTRACTED]
- [[order_]] - `defines` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]
- [[words]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120