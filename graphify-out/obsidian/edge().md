---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 92"
location: "L393"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_92
---

# edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

[bench/freeform_trial.cpp:393](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:393)

```cpp
// The distance to the nearest edge of a freeform face.
double edge(const fg::brep::FaceSet::Data& d, const Vec3& p) {
  double best = kInf;
  for (const fg::brep::PFace& f : d.faces) {
    if (f.free != nullptr) {
      for_edges(
          d.edges, f, [&](const fg::Box3& b) { return fg::brep::box_distance(b, p) > best; },
          [&](std::uint32_t i) {
            best = std::min(best, nearest_on(d, d.edges[f.trim[i].edge], p).distance.hi());
            return true;
          });
    }
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[for_edges()]] - `calls` [INFERRED]
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `contains` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [INFERRED]
- [[nearest_on()_1]] - `calls` [INFERRED]
- [[run()_8]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_92