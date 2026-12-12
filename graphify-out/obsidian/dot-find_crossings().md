---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L496"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .find_crossings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:496](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:496)

```cpp
  // Every edge of the octree that no finer cell divides and whose ends are on different sides.
  void find_crossings() {
    crossings_.clear();
    out_.open = 0;
    std::vector<std::uint32_t> live;
    std::vector<Vec3> corners;
    for (std::uint32_t c = 0; c < cells_.size(); ++c) {
      if (!cells_[c].live) continue;
      live.push_back(c);
      const Cell& k = cells_[c];
      for (std::uint32_t i = 0; i < 8; ++i) {
        corners.push_back(place(k.x + ((i & 1) != 0 ? k.size : 0),
                                k.y + ((i & 2) != 0 ? k.size : 0),
                                k.z + ((i & 4) != 0 ? k.size : 0)));
      }
    }
    const std::vector<eval::Sample> at = field_.ask(corners, eval::Certify::None);
    const auto known = [](const eval::Sample& s) {
      return std::isfinite(s.value) && std::isfinite(s.error_bound);
    };

    struct Root {
      Vec3 in, out;  // the ends, on either side of the surface
      double v_in, v_out;
      eval::Sample s;
      Vec3 p;
      bool done = false;
    };
    std::vector<Root> roots;
    std::unordered_set<std::uint64_t> seen;
    for (std::size_t l = 0; l < live.size(); ++l) {
      const Cell k = cells_[live[l]];
      for (std::uint32_t axis = 0; axis < 3; ++axis) {
        const std::uint32_t u = (axis + 1) % 3;
        const std::uint32_t v = (axis + 2) % 3;
        for (std::uint32_t side = 0; side < 4; ++side) {
          const std::uint32_t i = ((side & 1) << u) | ((side >> 1) << v);
          const eval::Sample& a = at[8 * l + i];
          const eval::Sample& b = at[8 * l + (i | (1U << axis))];
          const bool sure = known(a) && known(b);
          if (sure && (a.value < 0.0) == (b.value < 0.0)) continue;
          std::uint32_t start[3] = {k.x, k.y, k.z};
          if ((side & 1) != 0) start[u] += k.size;
          if ((side >> 1) != 0) start[v] += k.size;
          std::int64_t mid[3] = {2 * std::int64_t{start[0]}, 2 * std::int64_t{start[1]},
                                 2 * std::int64_t{start[2]}};
          mid[axis] += k.size;
          std::array<std::uint32_t, 4> around{};
          bool whole = true;  // no cell around it is finer
          bool inside = true;
          constexpr int kTurn[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
          for (std::size_t t = 0; t < 4; ++t) {
            std::int64_t q[3] = {mid[0], mid[1], mid[2]};
            q[u] += kTurn[t][0];
            q[v] += kTurn[t][1];
            around[t] = locate(q[0], q[1], q[2]);
            if (around[t] == kNone) {
              inside = false;
            } else if (cells_[around[t]].size < k.size) {
              whole = false;
            }
          }
          if (!whole) continue;
          const std::uint64_t key = (std::uint64_t{start[0]} << 44) |
                                    (std::uint64_t{start[1]} << 24) |
                                    (std::uint64_t{start[2]} << 4) | axis;
          if (!seen.insert(key).second) continue;
          if (!sure || !inside) {
            ++out_.open;
            continue;
          }
          Crossing x;
          x.cells = around;
          const Vec3 pa = corners[8 * l + i];
          const Vec3 pb = corners[8 * l + (i | (1U << axis))];
          const bool up = a.value < 0.0;  // the outside is towards the end of the edge
          if (!up) std::reverse(x.cells.begin(), x.cells.end());
          crossings_.push_back(x);
          Root r;
          r.in = up ? pa : pb;
```
*… 48 more lines: [src/mesh/surface.cpp:495-622](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:495)*
<!-- context:end -->

## Connections
- [[dot-locate()_1]] - `calls` [EXTRACTED]
- [[dot-place()_1]] - `calls` [EXTRACTED]
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[size_3]] - `calls` [EXTRACTED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179