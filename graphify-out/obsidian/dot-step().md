---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 184"
location: "L717"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:717](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:717)

```cpp
  double step() const { return 0.02 * out_.tolerance; }  // of the check, see Field::upper
```
<!-- context:end -->

## Connections
- [[dot-check_triangles()]] - `calls` [EXTRACTED]
- [[dot-make_triangles()]] - `calls` [EXTRACTED]
- [[dot-place_corners()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184