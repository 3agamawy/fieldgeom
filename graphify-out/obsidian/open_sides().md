---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# open_sides()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:156)

```cpp
// Every side of a triangle is used once in each direction: the surface is closed. Corners that
// stand in one place count as one.
std::size_t open_sides(const Surface& s) {
  std::map<std::array<double, 3>, std::uint32_t> places;
  std::vector<std::uint32_t> at(s.points.size());
  for (std::size_t i = 0; i < s.points.size(); ++i) {
    const Vec3& p = s.points[i];
    at[i] = places.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(places.size()))
                .first->second;
  }
  std::map<std::pair<std::uint32_t, std::uint32_t>, int> sides;
  for (std::size_t t = 0; t + 2 < s.triangles.size(); t += 3) {
    for (int k = 0; k < 3; ++k) {
      const std::uint32_t a = at[s.triangles[t + k]];
      const std::uint32_t b = at[s.triangles[t + (k + 1) % 3]];
      if (a == b) continue;
      sides[{std::min(a, b), std::max(a, b)}] += a < b ? 1 : -1;
    }
  }
  return static_cast<std::size_t>(
      std::count_if(sides.begin(), sides.end(), [](const auto& e) { return e.second != 0; }));
}
```
<!-- context:end -->

## Connections
- [[Surface_15]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46