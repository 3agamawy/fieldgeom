---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# sample_leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:77)

```cpp
// Seeded points in the leaf's box, each moved onto the leaf's surface, and the whole shape asked
// at each of them.
LeafTally sample_leaf(const compile::Program& program, std::uint32_t index,
                      const CheckOptions& options) {
  const compile::Leaf& leaf = program.leaves[index];
  LeafTally out;
  const std::uint32_t count = face_count(program, leaf);
  out.faces.resize(count);
  for (Tally& t : out.faces) {
    t.has.assign(options.sectors, 0);
    t.shows.assign(options.sectors, 0);
  }
  Box3 box = leaf.bounds;
  if (!finite(box)) {  // a plane has no end: the part of it that lies in the box of the shape
    box = program.bounds;
  }
  if (!finite(box) || count == 0 || options.sectors == 0) {
    return out;
  }
  const Vec3 size = box.hi - box.lo;
  std::mt19937_64 rng(options.seed ^ (leaf.source.v * 0x9e3779b97f4a7c15ULL) ^
                      (std::uint64_t{leaf.instance} << 32));
  // Not std::uniform_real_distribution: its numbers differ between standard libraries.
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  const bool round = has_axis(leaf.kind);
  const std::uint32_t n = is_primitive(leaf.kind) ? options.samples : options.imported_samples;
  for (std::uint32_t i = 0; i < n; ++i) {
    const double ux = unit();
    const double uy = unit();
    const double uz = unit();
    const Vec3 p{box.lo.x + ux * size.x, box.lo.y + uy * size.y, box.lo.z + uz * size.z};
    const compile::LeafSample on_leaf = compile::leaf_eval(program, index, p);
    if (!on_leaf.has_closest || on_leaf.face >= count) {
      continue;
    }
    const Vec3 q = on_leaf.closest.mid();
    if (!std::isfinite(q.x) || !std::isfinite(q.y) || !std::isfinite(q.z)) {
      continue;
    }
    std::uint32_t sector = 0;
    if (round) {
      const Vec3 own = leaf.place.to_local.apply(IVec3(q)).mid();
      const double turn = (std::atan2(own.y, own.x) + std::numbers::pi) / (2.0 * std::numbers::pi);
      sector = std::min(options.sectors - 1,
                        static_cast<std::uint32_t>(turn * static_cast<double>(options.sectors)));
    }
    Tally& t = out.faces[on_leaf.face];
    ++t.samples;
    t.has[sector] = 1;
    const eval::Detail at = eval::evaluate(program, q);
    if (at.sample.status == eval::Status::Unknown) {
      ++t.unknown;
      continue;
    }
    // On the surface of the part: the min/max expression is zero there.
    if (at.field.lo() > kOnSurface || at.field.hi() < -kOnSurface) {
      continue;
    }
    t.bound_only += at.sample.status == eval::Status::BoundOnly ? 1 : 0;
    if (at.sample.patch == eval::PatchId{leaf.source.v, on_leaf.face, leaf.instance}) {
      ++t.shown;
      t.shows[sector] = 1;
    } else {
      ++t.covered;
    }
  }
  out.sampled = true;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-apply()_1]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-sampled_leaf()]] - `calls` [EXTRACTED]
- [[CheckOptions]] - `references` [EXTRACTED]
- [[LeafTally]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[face_count()_1]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[finite()]] - `calls` [EXTRACTED]
- [[has_axis()]] - `calls` [EXTRACTED]
- [[is_primitive()_1]] - `calls` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds