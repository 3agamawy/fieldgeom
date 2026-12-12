---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:36)

```cpp
  Vec3 at(double w, double rho, double angle) const {
    return o + w * z + rho * (std::cos(angle) * x + std::sin(angle) * y);
  }
```
<!-- context:end -->

## Connections
- [[Round]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306