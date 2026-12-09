---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L872"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# part_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:872](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:872)

```cpp
std::int64_t part_of(const Bricks& whole, int level, const Vec3& p) {
  const brick::View& v = whole.shape;
  const double fx = (p.x - v.x) * v.scale;
  const double fy = (p.y - v.y) * v.scale;
  const double fz = (p.z - v.z) * v.scale;
  const double top = static_cast<double>(1U << brick::kLevels);
  if (!(fx >= 0.0 && fy >= 0.0 && fz >= 0.0 && fx < top && fy < top && fz < top)) {
    return -1;
  }
  const int shift = brick::kLevels - level;
  const auto x = static_cast<std::int64_t>(static_cast<std::uint32_t>(fx) >> shift);
  const auto y = static_cast<std::int64_t>(static_cast<std::uint32_t>(fy) >> shift);
  const auto z = static_cast<std::int64_t>(static_cast<std::uint32_t>(fz) >> shift);
  return (((z << level) | y) << level) | x;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[int64_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217