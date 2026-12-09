---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# refine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:128)

```cpp
void refine(TriangleMesh& mesh, double longest, std::size_t most) {
  if (!(longest > 0.0)) return;
  std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> halves;
  for (std::size_t i = 0; i < mesh.triangles.size() && mesh.triangles.size() / 3 < most;) {
    std::uint32_t c[3] = {mesh.triangles[i], mesh.triangles[i + 1], mesh.triangles[i + 2]};
    int side = 0;
    double far = -1.0;
    for (int k = 0; k < 3; ++k) {
      const double len = norm(mesh.points[c[(k + 1) % 3]] - mesh.points[c[k]]);
      if (len > far) {
        far = len;
        side = k;
      }
    }
    if (!(far > longest)) {
      i += 3;
      continue;
    }
    const std::uint32_t a = c[side];
    const std::uint32_t b = c[(side + 1) % 3];
    const std::uint32_t o = c[(side + 2) % 3];
    const auto [it, fresh] =
        halves.try_emplace(std::minmax(a, b), static_cast<std::uint32_t>(mesh.points.size()));
    if (fresh) mesh.points.push_back(0.5 * (mesh.points[a] + mesh.points[b]));
    const std::uint32_t m = it->second;
    mesh.triangles[i] = a;
    mesh.triangles[i + 1] = m;
    mesh.triangles[i + 2] = o;
    mesh.triangles.insert(mesh.triangles.end(), {m, b, o});
  }
}
```
<!-- context:end -->

## Connections
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[size_t_3]] - `references` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104