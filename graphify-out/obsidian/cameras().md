---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 464"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_464
---

# cameras()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:91](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:91)

```cpp
std::vector<view::Camera> cameras(const fg::compile::Program& program, std::uint32_t width,
                                  std::uint32_t rows) {
  const fg::Box3& b = program.bounds;
  const Vec3 centre = 0.5 * (b.lo + b.hi);
  const double reach = norm(b.hi - b.lo);
  std::vector<view::Camera> out;
  const Vec3 from[] = {{0.3, -0.5, 0.8}, {1.0, 0.2, 0.15}, {-0.6, 0.7, -0.4}};
  for (const Vec3& way : from) {
    view::Camera c;
    c.target = centre;
    c.eye = centre + (1.5 * reach / norm(way)) * way;
    c.height = 1.05 * reach;
    c.width = width;
    c.rows = rows;
    out.push_back(c);
  }
  view::Camera near = out.front();
  near.perspective = true;
  near.height = 0.8;  // of the picture one millimetre in front of the eye
  out.push_back(near);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Camera_7]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[uint32_t_93]] - `references` [EXTRACTED]
- [[vector_138]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_464