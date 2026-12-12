---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# singles()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:224](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:224)

```cpp
std::vector<float> singles(std::span<const Vec3> points) {
  std::vector<float> out;
  out.reserve(3 * points.size());
  for (const Vec3& p : points) {
    for (const double v : {p.x, p.y, p.z}) out.push_back(static_cast<float>(v));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[surface_pack()]] - `calls` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]
- [[witness_pack()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171