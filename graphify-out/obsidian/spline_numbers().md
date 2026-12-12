---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# spline_numbers()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:81)

```cpp
// After the degree (and an edge's parameters).
std::string spline_numbers(const std::vector<double>& knots, const std::vector<double>& weights,
                           const std::vector<Vec3>& points) {
  return " knots=" + plain(knots) + (weights.empty() ? "" : " weights=" + plain(weights)) +
         " points=" + points_text(points);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edge_text()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[plain()_1]] - `calls` [EXTRACTED]
- [[points_text()]] - `calls` [EXTRACTED]
- [[string_66]] - `references` [EXTRACTED]
- [[swept_text()]] - `calls` [EXTRACTED]
- [[vector_75]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243