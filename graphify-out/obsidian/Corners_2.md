---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 435"
location: "L14"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_435
---

# Corners

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:14](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:14)

```cpp
class Corners {
 public:
  explicit Corners(TriangleMesh& mesh) : mesh_(mesh) {}
  std::uint32_t add(const Vec3& p) {
    const auto [it, fresh] =
        seen_.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(mesh_.points.size()));
    if (fresh) mesh_.points.push_back(p);
    return it->second;
  }

 private:
  TriangleMesh& mesh_;
  std::map<std::array<double, 3>, std::uint32_t> seen_;
};
```
<!-- context:end -->

## Connections
- [[dot-Corners()_1]] - `method` [EXTRACTED]
- [[dot-add()_7]] - `method` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[array_13]] - `references` [EXTRACTED]
- [[map_12]] - `references` [EXTRACTED]
- [[seen__1]] - `defines` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]
- [[triangle()]] - `references` [EXTRACTED]
- [[uint32_t_91]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_435