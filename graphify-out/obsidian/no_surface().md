---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# no_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:86)

```cpp
brep::FaceSurface no_surface(const char* why) {
  brep::FaceSurface s;
  s.why = why;
  return s;
}
```
<!-- context:end -->

## Connections
- [[FaceSurface]] - `references` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[surface_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56