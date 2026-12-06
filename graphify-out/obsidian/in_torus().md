---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L298"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# in_torus()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:298](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:298)

```cpp
// The face is a rectangle in the torus's two angles, so no path is needed.
Tri in_torus(const PFace& f, const IVec3& q) {
  const IVec3 l = to_frame(f.g.frame, q);
  const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
  return both(on_stretch(f.around, l.x, l.y), on_stretch(f.tube, rho - Interval(f.g.big), l.z));
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[both()]] - `calls` [INFERRED]
- [[in_trim()]] - `calls` [EXTRACTED]
- [[on_stretch()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders