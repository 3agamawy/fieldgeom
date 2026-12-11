---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 119"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_119
---

# slice()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:117](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:117)

```cpp
void slice(const compile::Program& program, const SliceRequest& request,
           std::span<eval::Sample> out) {
  const std::vector<Vec3> points = slice_points(request);
  for (std::size_t k = 0; k < points.size() && k < out.size(); ++k) {
    out[k] = probe(program, points[k]);
  }
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Sample_5]] - `references` [EXTRACTED]
- [[SliceRequest_2]] - `references` [EXTRACTED]
- [[probe()]] - `calls` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]
- [[slice_points()]] - `calls` [EXTRACTED]
- [[span_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_119