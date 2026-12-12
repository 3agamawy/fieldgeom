---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# mix()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:46)

```cpp
Control mix(const Control& a, const Control& b, double t) {
  const double s = 1.0 - t;
  return {s * a.x + t * b.x, s * a.y + t * b.y, s * a.z + t * b.z, s * a.w + t * b.w};
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[to_pieces()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116