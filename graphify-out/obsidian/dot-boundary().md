---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L842"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .boundary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:842](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:842)

```cpp
  // The pieces of a face's boundary that can be nearest to a foot point of the cell.
  bool boundary(const PFace& f, const std::vector<Corner>& corners, const Lists& lists, double H,
                double face_radii, std::uint32_t& votes) {
    const Vec3 q = foot(f.g, c_).point.mid();
    const double wide = spread(f.g, c_, H);
    double nearest = kInf;
    Anchors anchors;
    for_edges(
        d_.edges, f, [&](const Box3& b) { return box_distance(b, q) > nearest; },
        [&](std::uint32_t i) {
          const Nearest n = nearest_on(d_, d_.edges[f.trim[i].edge], q);
          nearest = std::min(nearest, n.distance.hi());
          anchors.offer(n.distance.hi(), n.point.mid());
          return true;
        });
    const double all = 2.0 * (f.g.r + f.g.big) + norm(f.box.hi - f.box.lo) + nearest;
    const double X = std::min(wide * (1.0 + 1e-9) + 1e-9 * (1.0 + d_.reach), all);
    const double limit = nearest + 2.0 * X;
    const Corners feet = feet_of(f.g, lists, q, H, X, anchors);
    // The error of a foot point, and of the votes on it.
    const double rho = norm(to_local(f.g.frame, c_));
    const double across = kU * (40.0 * H + 8.0 * rho);
    const std::size_t tau = words.size();
    put(0.0);
    put(f.g.kind == SurfaceKind::Plane ? 0.0 : 4.0 * across);
    put(q - c_);
    double radii = 0.0;
    double stray = 0.0;
    std::vector<std::pair<std::uint32_t, Vec3>> seen;
    const bool ok = for_edges(
        d_.edges, f, [&](const Box3& b) { return box_distance(b, q) > limit; },
        [&](std::uint32_t i) {
          const TrimUse& use = f.trim[i];
          const PEdge& e = d_.edges[use.edge];
          const Nearest n = nearest_on(d_, e, q);
          if (n.distance.lo() > limit || feet.beats(q, e, n.point.mid())) {
            return true;
          }
          if (votes > 1000) {
            return false;
          }
          bool whole = false;
          const auto across_at = [&](const Vec3& x) {
            return left_of(f, use.along, x, grows_at(e.st, x));
          };
          if (!plain(e)) {
            for (const Link& k : s_.chains[use.edge]) {
              if (out_of_reach(k, feet, q, limit)) {
                continue;
              }
              ++votes;
              // What the nearest point x' of a link says is what a point x of the edge says that
              // lies within `off` of x' on the same part of the edge: the two ways into the face
              // are within kTurn of each other, and the two points within `off`, which tauA
              // holds. And x is at most 2 off farther from the foot than the nearest point of the
              // whole boundary, so both tell the same side unless two pieces of the boundary pass
              // that close to each other, and then the votes disagree and the point is redone.
              if (k.arc.off < kInf) {
                link(k, q, X, true, 0, left_of(f, use.along, k.middle, k.way), radii);
                stray = std::max(stray, k.arc.off);
              } else {
                put_word(brick::kRedo);
                numbers_of_box(k.arc.box, q);
              }
            }
          } else if (curve(e, q, X, true, 0, across_at, whole, radii)) {
            ++votes;
          }
          if (has_ends(e) && !whole) {
            for (const int end : {0, 1}) {
              const Vec3 x = end_point(e, end);
              const std::uint32_t v = end == 0 ? e.v0 : e.v1;
              const bool known = std::any_of(seen.begin(), seen.end(), [&](const auto& other) {
                return other.first == v && norm(other.second - x) < kSame;
              });
              if (known || norm(x - q) > limit || feet.beats(q, x)) {
                continue;
              }
              seen.emplace_back(v, x);
              put_word(brick::kPoint);
```
*… 13 more lines: [src/brep/bricks_build.cpp:841-933](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:841)*
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-end_point()]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[dot-feet_of()]] - `calls` [EXTRACTED]
- [[dot-has_ends()]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-numbers_of_box()]] - `calls` [EXTRACTED]
- [[dot-out_of_reach()]] - `calls` [EXTRACTED]
- [[dot-put()]] - `calls` [EXTRACTED]
- [[dot-put_word()]] - `calls` [EXTRACTED]
- [[Corner]] - `references` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [INFERRED]
- [[distance_error()]] - `calls` [EXTRACTED]
- [[foot_3]] - `calls` [EXTRACTED]
- [[for_edges()]] - `calls` [INFERRED]
- [[grows_at()]] - `calls` [EXTRACTED]
- [[left_of()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[plain()]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89