---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L240"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .weights()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:240](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:240)

```cpp
  // Weights by their share of the largest: all of them times one number give the same shape.
  void weights(const std::vector<double>& w, bool up) {
    if (w.empty()) return;
    const std::size_t n = w.size();
    const double most = *std::max_element(w.begin(), w.end());
    for (std::size_t i = 0; i < n; ++i) length(reach_ * w[up ? i : n - 1 - i] / most);
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-length()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[vector_121]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41