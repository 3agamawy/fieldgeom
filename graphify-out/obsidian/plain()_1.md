---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# plain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:67)

```cpp
// Knots, weights and parameters: they do not change when the part moves.
std::string plain(const std::vector<double>& list) {
  std::string t = "(";
  for (const double v : list) t += (t.size() == 1 ? "" : ", ") + number(v, 1e12);
  return t + ")";
}
```
<!-- context:end -->

## Connections
- [[dot-number()_2]] - `calls` [EXTRACTED]
- [[edge_text()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[spline_numbers()]] - `calls` [EXTRACTED]
- [[string_56]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243