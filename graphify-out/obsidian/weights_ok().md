---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L261"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# weights_ok()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:261](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:261)

```cpp
bool weights_ok(const std::vector<double>& w, std::size_t n) {
  return w.empty() ||
         (w.size() == n && std::all_of(w.begin(), w.end(), [](double v) { return v > 0.0; }));
}
```
<!-- context:end -->

## Connections
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_bspline()]] - `calls` [EXTRACTED]
- [[read_spline()]] - `calls` [EXTRACTED]
- [[size_t_33]] - `references` [EXTRACTED]
- [[vector_75]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243