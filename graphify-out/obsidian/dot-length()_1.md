---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .length()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:77)

```cpp
  void length(double v) { put(std::llround(std::clamp(v / kStep, -9e18, 9e18))); }
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-knots()]] - `calls` [EXTRACTED]
- [[dot-put()_3]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[dot-vector()_1]] - `calls` [EXTRACTED]
- [[dot-weights()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41