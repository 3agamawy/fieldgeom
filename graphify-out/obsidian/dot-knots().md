---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .knots()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:247](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:247)

```cpp
  // Knots by where they lie from the first to the last: the same shape in another parameter.
  void knots(const std::vector<double>& t, bool up) {
    const std::size_t k = t.size();
    if (k == 0) return;
    const double lo = t.front();
    const double hi = t.back();
    for (std::size_t i = 0; i < k; ++i) {
      length(reach_ * (up ? t[i] - lo : hi - t[k - 1 - i]) / (hi - lo));
    }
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