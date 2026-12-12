---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# triangle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:29)

```cpp
void triangle(TriangleMesh& mesh, Corners& corners, const Vec3 (&p)[3]) {
  const std::uint32_t c[3] = {corners.add(p[0]), corners.add(p[1]), corners.add(p[2])};
  if (c[0] != c[1] && c[1] != c[2] && c[2] != c[0]) {
    mesh.triangles.insert(mesh.triangles.end(), {c[0], c[1], c[2]});
  }
}
```
<!-- context:end -->

## Connections
- [[Corners_2]] - `references` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[read_binary()]] - `calls` [EXTRACTED]
- [[read_text()]] - `calls` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104