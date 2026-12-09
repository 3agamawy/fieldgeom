---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L694"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .away()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::away` · in [[patch.cpp]] · [src/brep/patch.cpp:694](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:694)

```cpp
  double away(const Box3& b) const {
    const double dx = std::max({b.lo.x - p_.x, p_.x - b.hi.x, 0.0});
    const double dy = std::max({b.lo.y - p_.y, p_.y - b.hi.y, 0.0});
    const double dz = std::max({b.lo.z - p_.z, p_.z - b.hi.z, 0.0});
    return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
  }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_4]] - `calls` [EXTRACTED]
- [[dot-run()_14]] - `calls` [EXTRACTED]
- [[dot-settle()_1]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153