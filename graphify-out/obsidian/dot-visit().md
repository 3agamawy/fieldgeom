---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 120"
location: "L1061"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# .visit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:1061](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1061)

```cpp
  // Returns the octree entry of the cell: a cell, or eight more entries.
  std::uint32_t visit(const Vec3& c, double half, int level, const Lists& lists) {
    const double H = corner(half, d_.reach);
    const double reach = lists.upper + 2.0 * H + 1e-9 * (1.0 + d_.reach);
    // Far from the solid the error comes from the distance itself, and splitting does not help.
    const bool too_far = distance_error(0.0, lists.upper - 2.0 * H, 0.0) > s_.options.most_error;
    const bool may_split = level < s_.options.deepest && cells.size() < most_cells && !too_far;
    // Splitting makes eight cells out of one, and is worth that only where enough points fall into
    // the cell and have enough work there. The shares of one level add up to its mean work, so no
    // level splits more than (mean work) / worth cells.
    const double share = std::ldexp(1.0, -3 * level);
    const auto split = [&](double work) {
      return may_split && work > s_.options.entries && work * share > s_.options.worth;
    };
    const std::size_t size = lists.faces.size() + lists.edges.size();
    if (size <= 96 || !split(static_cast<double>(size))) {
      const bool written = size < 4000 && encoder_.write(c, H, lists, reach);
      const bool good = written && encoder_.error <= s_.options.most_error;
      if (!split(good ? encoder_.cost : kReferenceWork)) {
        brick::Cell cell{};
        cell.x = c.x;
        cell.y = c.y;
        cell.z = c.z;
        cell.side = good ? lists.side : brick::kAllRedo;
        if (cell.side == brick::kAllRedo) {
          cell.first = !written ? brick::kTooLong : brick::kTooCoarse;
          cell.count = static_cast<std::uint32_t>(level);
        } else {
          cell.first = static_cast<std::uint32_t>(words.size());
          cell.count = encoder_.count;
          cell.error = std::nextafter(static_cast<float>(encoder_.error), 1.0F);
          words.insert(words.end(), encoder_.words.begin(), encoder_.words.end());
        }
        cells.push_back(cell);
        return brick::kLeafBit | static_cast<std::uint32_t>(cells.size() - 1);
      }
    }
    const auto at = static_cast<std::uint32_t>(nodes.size());
    nodes.resize(nodes.size() + 8);
    const double quarter = 0.5 * half;
    for (std::uint32_t i = 0; i < 8; ++i) {
      const Vec3 to = child(c, quarter, i);
      Lists mine;
      narrow(to, quarter, norm(to - c), lists, mine);
      const std::uint32_t entry = visit(to, quarter, level + 1, mine);
      nodes[at + i] = entry;
    }
    return at;
  }
```
<!-- context:end -->

## Connections
- [[dot-child()]] - `calls` [EXTRACTED]
- [[dot-corner()]] - `calls` [EXTRACTED]
- [[dot-narrow()]] - `calls` [EXTRACTED]
- [[dot-visit()]] - `calls` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[Task]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[build_bricks()]] - `calls` [EXTRACTED]
- [[distance_error()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120