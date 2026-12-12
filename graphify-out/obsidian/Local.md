---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# Local

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:130)

```cpp
// ------------------------------------------------------------------------------- the state
struct Local {
  std::shared_ptr<const compile::Program> program;
  double on = 0.0;  // a point this near to the surface counts as on it, bound not counted
};
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `references` [EXTRACTED]
- [[on]] - `defines` [EXTRACTED]
- [[program_2]] - `defines` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172