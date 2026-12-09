---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# moved()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:51)

```cpp
Control moved(const Control& c, const Vec3& by) {
  return {c.x + c.w * by.x, c.y + c.w * by.y, c.z + c.w * by.z, c.w};
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[from_extrusion()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116