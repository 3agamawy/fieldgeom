---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L627"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .PatchSolver()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::PatchSolver` · in [[patch.cpp]] · [src/brep/patch.cpp:627](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:627)

```cpp
  PatchSolver(const PatchFace& f, const Vec3& p, double limit, bool trimmed)
      : f_(f),
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchFacenearest()]] - `calls` [EXTRACTED]
- [[PatchFacenearest_untrimmed()]] - `calls` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153