---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .two_way()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:88)

```cpp
  // One without a front and a back, with a weight.
  void two_way(Vec3 d, double weight) {
    d = turned(d);
    vector((weight * upper_half(d)) * d);
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[dot-turned()_1]] - `calls` [EXTRACTED]
- [[dot-vector()_1]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[upper_half()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41