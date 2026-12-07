---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L1142"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# build_bricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:1142](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1142)

```cpp
std::shared_ptr<const Bricks> build_bricks(std::shared_ptr<const FaceSet> set,
                                           const BrickOptions& options) {
  const FaceSet::Data& d = set->data();
  if (!d.info.closed || d.info.unbounded != 0 || d.exact.empty() || !d.info.bounds.is_finite()) {
    return nullptr;
  }
  Shared shared{*set, d, options, {}, {}};
  shared.options.deepest = std::clamp(options.deepest, 2, brick::kLevels);
  shared.chains.resize(d.edges.size());
  for (std::size_t i = 0; i < d.edges.size(); ++i) {
    if (!plain(d.edges[i])) {
      shared.chains[i] = chain_of(d, d.edges[i]);
    }
  }
  shared.corners.resize(d.faces.size());
  for (const std::uint32_t index : d.exact) {
    shared.corners[index] = corners_of(d, d.faces[index]);
  }

  auto out = std::make_shared<Bricks>();
  out->set = set;
  out->allow = options.allow;
  out->slack = d.slack;
  const Vec3 size = d.info.bounds.hi - d.info.bounds.lo;
  out->side = std::max({size.x, size.y, size.z}) * (1.0 + 2.0 * options.margin);
  const Vec3 centre = 0.5 * (d.info.bounds.lo + d.info.bounds.hi);
  const double half = 0.5 * out->side;
  out->low = centre - Vec3{half, half, half};

  // The first two levels one after the other, then one task for each of the 64 cells below.
  Lists all;
  for (const std::uint32_t index : d.exact) {
    all.faces.push_back({index, false});
  }
  std::vector<char> used(d.edges.size(), 0);
  for (const std::uint32_t index : d.exact) {
    for (const TrimUse& use : d.faces[index].trim) {
      used[use.edge] = 1;
    }
  }
  for (std::uint32_t i = 0; i < d.edges.size(); ++i) {
    if (used[i] != 0) {
      all.edges.push_back(i);
    }
  }
  all.dark = d.boxes;
  std::vector<std::unique_ptr<Task>> tasks;
  std::vector<std::uint32_t> entry(64);
  for (int i = 0; i < 64; ++i) {
    tasks.push_back(nullptr);
  }
  std::atomic<int> next{0};
  const auto work = [&] {
    for (int i = next++; i < 64; i = next++) {
      auto task = std::make_unique<Task>(shared);
      task->most_cells = options.cells / 16;
      Lists lists[3];
      lists[0] = all;
      Vec3 c = centre;
      double h = half;
      for (int level = 1; level <= 2; ++level) {
        const Vec3 to =
            Task::child(c, 0.5 * h, static_cast<std::uint32_t>(level == 1 ? i / 8 : i % 8));
        h *= 0.5;
        task->narrow(to, h, level == 1 ? kInf : norm(to - c), lists[level - 1], lists[level]);
        c = to;
      }
      entry[static_cast<std::size_t>(i)] = task->visit(c, h, 2, lists[2]);
      tasks[static_cast<std::size_t>(i)] = std::move(task);
    }
  };
  std::vector<std::thread> pool;
  for (unsigned i = 1; i < std::max(1U, options.threads); ++i) {
    pool.emplace_back(work);
  }
  work();
  for (std::thread& t : pool) {
    t.join();
  }

```
*… 42 more lines: [src/brep/bricks_build.cpp:1142-1263](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1142)*
<!-- context:end -->

## Connections
- [[dot-data()]] - `calls` [INFERRED]
- [[dot-narrow()]] - `calls` [EXTRACTED]
- [[dot-visit()]] - `calls` [EXTRACTED]
- [[BrickOptions]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `calls` [INFERRED]
- [[chain_of()]] - `calls` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[plain()]] - `calls` [EXTRACTED]
- [[run()_3]] - `calls` [INFERRED]
- [[shared_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104