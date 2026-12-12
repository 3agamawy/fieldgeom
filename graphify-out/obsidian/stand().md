---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L481"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# stand()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:481](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:481)

```cpp
Standing stand(const Group& group, std::uint64_t seed, int count) {
  Standing s;
  std::vector<std::string> files;
  std::mt19937_64 rng(seed);
  for (const Group::One& one : group.solids) {
    std::size_t k = 0;
    while (k < files.size() && files[k] != one.file) {
      ++k;
    }
    if (k == files.size()) {
      files.emplace_back(one.file);
      s.bricks.push_back(bricks_of(one.file, fg::brep::motion_options()));
    }
    const Bricks& b = *s.bricks[k];
    const fg::Frame3 at = frame(one);
    s.placed.push_back(brick::placed(b.view(), at, b.set->info().bounds));
    s.stands.push_back({b.set.get(), at});
    s.places.push_back({static_cast<std::uint32_t>(k), at, b.set->info().bounds});
    s.slack = std::max(s.slack, static_cast<double>(b.slack));
    for (const Vec3& p : points_of(b, rng, count)) {
      s.points.push_back(to_world(at, p));
    }
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[Group_2]] - `references` [EXTRACTED]
- [[Standing]] - `references` [EXTRACTED]
- [[TEST()_44]] - `calls` [EXTRACTED]
- [[bricks_of()_1]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[frame()]] - `calls` [EXTRACTED]
- [[placed_11]] - `calls` [EXTRACTED]
- [[points_of()_2]] - `calls` [EXTRACTED]
- [[uint64_t_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48