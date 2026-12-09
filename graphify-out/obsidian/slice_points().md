---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 119"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_119
---

# slice_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:103)

```cpp
std::vector<Vec3> slice_points(const SliceRequest& r) {
  std::vector<Vec3> out;
  if (r.nx < 2 || r.ny < 2) return out;
  out.reserve(std::size_t{r.nx} * r.ny);
  for (std::uint32_t j = 0; j < r.ny; ++j) {
    const double y = -0.5 * r.height + j * (r.height / (r.ny - 1));
    for (std::uint32_t i = 0; i < r.nx; ++i) {
      const double x = -0.5 * r.width + i * (r.width / (r.nx - 1));
      out.push_back(r.plane.origin + x * r.plane.x + y * r.plane.y);
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[SliceRequest_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]
- [[slice()]] - `calls` [EXTRACTED]
- [[vector_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_119