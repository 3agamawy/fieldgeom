---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 234"
location: "L762"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# brick_tables()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:762](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:762)

```cpp
std::shared_ptr<const brick::Tables> brick_tables(const FaceSet& set, const BrickOptions& options) {
  const FaceSet::Data& d = set.data();
  // Where the surface passes through itself the nearest face does not tell the side.
  if (!d.info.closed || d.info.crossing || d.info.unbounded != 0 || d.exact.empty() ||
      !d.info.bounds.is_finite()) {
    return nullptr;
  }
  auto out = std::make_shared<brick::Tables>();
  const Vec3 size = d.info.bounds.hi - d.info.bounds.lo;
  const double side = std::max({size.x, size.y, size.z}) * (1.0 + 2.0 * options.margin);
  const Vec3 mid = 0.5 * (d.info.bounds.lo + d.info.bounds.hi);
  brick::Plan& plan = out->plan;
  plan.mid = flat(mid);
  plan.half = 0.5 * side;
  plan.most_error = options.most_error;
  plan.far_error = options.far_error;
  plan.worth = options.worth;
  plan.tolerance = d.info.tolerance;
  plan.slack = d.slack;
  plan.eps = 1e-9 * (1.0 + d.reach);
  plan.entries = options.entries;
  plan.most_cells = options.cells;
  plan.deepest = std::clamp(options.deepest, 2, brick::kLevels);
  plan.same = static_cast<float>(std::max(brick::kSame, 1e-6 * side));
  Filler(d, mid, *out).all();
  brick::View& v = out->view;
  v.x = mid.x - plan.half;
  v.y = mid.y - plan.half;
  v.z = mid.z - plan.half;
  v.scale = static_cast<double>(1U << brick::kLevels) / side;
  v.allow = static_cast<float>(options.allow);
  v.slack = static_cast<float>(d.slack);
  v.patches = {nullptr, nullptr, nullptr, nullptr,
               mid.x,   mid.y,   mid.z,   static_cast<float>(1e-6 * side)};
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-Filler()]] - `calls` [EXTRACTED]
- [[dot-data()_1]] - `calls` [INFERRED]
- [[BrickOptions]] - `references` [EXTRACTED]
- [[FaceSet_12]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [INFERRED]
- [[Tables_5]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `calls` [EXTRACTED]
- [[flat()]] - `calls` [EXTRACTED]
- [[run()_1]] - `calls` [INFERRED]
- [[shared_ptr_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234