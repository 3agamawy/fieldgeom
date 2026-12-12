---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 404"
location: "L574"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_404
---

# open_sides()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:574](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:574)

```cpp
std::uint64_t open_sides(const ExportMesh& mesh) {
  std::unordered_map<std::uint64_t, std::int32_t> uses;
  uses.reserve(mesh.triangles.size());
  for (std::size_t t = 0; t + 2 < mesh.triangles.size(); t += 3) {
    for (int s = 0; s < 3; ++s) {
      const std::uint64_t a = mesh.triangles[t + s];
      const std::uint64_t b = mesh.triangles[t + (s + 1) % 3];
      // A side run one way counts +1 and the other way -1: a closed mesh ends at 0 everywhere.
      if (a < b) {
        ++uses[(a << 32) | b];
      } else {
        --uses[(b << 32) | a];
      }
    }
  }
  std::uint64_t open = 0;
  for (const auto& [side, count] : uses) open += count != 0 ? 1 : 0;
  return open;
}
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `references` [EXTRACTED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_404