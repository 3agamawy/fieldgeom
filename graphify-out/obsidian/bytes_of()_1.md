---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 398"
location: "L328"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_398
---

# bytes_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:328](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:328)

```cpp
// The bytes a path's result takes on the page's side.
std::uint64_t bytes_of(const fg::mesh::Surface& s) {
  return s.points.size() * 12 + s.normals.size() * 12 + s.patch.size() * 4 + s.triangles.size() * 4;
}
```
<!-- context:end -->

## Connections
- [[DirectView]] - `references` [EXTRACTED]
- [[Surface_22]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[plate()_1]] - `calls` [EXTRACTED]
- [[spring()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_398