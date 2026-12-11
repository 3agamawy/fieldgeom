---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L258"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# knots_ok()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:258](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:258)

```cpp
bool knots_ok(const std::vector<double>& k) {
  return !k.empty() && std::is_sorted(k.begin(), k.end()) && k.front() < k.back();
}
```
<!-- context:end -->

## Connections
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_bspline()]] - `calls` [EXTRACTED]
- [[read_spline()]] - `calls` [EXTRACTED]
- [[vector_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243