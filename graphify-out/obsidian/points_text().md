---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# points_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:72)

```cpp
std::string points_text(const std::vector<Vec3>& points) {
  std::string t = "(";
  for (std::size_t i = 0; i < points.size(); ++i) {
    const Vec3& p = points[i];
    t += (i == 0 ? "" : ", ") + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z);
  }
  return t + ")";
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[spline_numbers()]] - `calls` [EXTRACTED]
- [[string_66]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]
- [[vector_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243