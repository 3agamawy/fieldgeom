---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# occupancy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:154)

```cpp
Occupancy occupancy(const SurfaceCells& cells, std::uint32_t most_a_side) {
  Occupancy o;
  if (cells.cells.empty() || !(cells.size > 0.0)) return o;
  Cell lo = cells.cells.front();
  Cell hi = lo;
  for (const Cell& c : cells.cells) {
    lo = {std::min(lo.i, c.i), std::min(lo.j, c.j), std::min(lo.k, c.k)};
    hi = {std::max(hi.i, c.i), std::max(hi.j, c.j), std::max(hi.k, c.k)};
  }
  const std::int64_t longest =
      std::max({std::int64_t{hi.i} - lo.i, std::int64_t{hi.j} - lo.j, std::int64_t{hi.k} - lo.k}) +
      1;
  std::int32_t by = 1;
  while (longest / by > static_cast<std::int64_t>(std::max<std::uint32_t>(1, most_a_side)) &&
         by < (1 << 28)) {
    by *= 2;
  }
  o.side = cells.size * by;
  o.first = {floor_div(lo.i, by), floor_div(lo.j, by), floor_div(lo.k, by)};
  o.nx = static_cast<std::uint32_t>(floor_div(hi.i, by) - o.first.i + 1);
  o.ny = static_cast<std::uint32_t>(floor_div(hi.j, by) - o.first.j + 1);
  o.nz = static_cast<std::uint32_t>(floor_div(hi.k, by) - o.first.k + 1);
  o.full.assign(std::size_t{o.nx} * o.ny * o.nz, 0);
  for (std::size_t n = 0; n < cells.cells.size(); ++n) {
    const Cell& c = cells.cells[n];
    const std::size_t a = static_cast<std::size_t>(floor_div(c.i, by) - o.first.i);
    const std::size_t b = static_cast<std::size_t>(floor_div(c.j, by) - o.first.j);
    const std::size_t d = static_cast<std::size_t>(floor_div(c.k, by) - o.first.k);
    std::uint8_t& cell = o.full[(d * o.ny + b) * o.nx + a];
    if (cell == 0) ++o.cells;
    cell = 1;
    o.any_open = o.any_open || cells.open[n] != 0;
  }
  return o;
}
```
<!-- context:end -->

## Connections
- [[SurfaceCells]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[direct_view()]] - `references` [EXTRACTED]
- [[floor_div()]] - `calls` [EXTRACTED]
- [[uint32_t_75]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345