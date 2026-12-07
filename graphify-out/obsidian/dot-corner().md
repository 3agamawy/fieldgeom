---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 120"
location: "L952"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# .corner()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:952](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:952)

```cpp
  static double corner(double half, double reach) {
    return half * 1.7320508075688772 * (1.0 + 1e-9) + 1e-12 * (1.0 + reach);
  }
```
<!-- context:end -->

## Connections
- [[dot-narrow()]] - `calls` [EXTRACTED]
- [[dot-visit()]] - `calls` [EXTRACTED]
- [[Task]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120