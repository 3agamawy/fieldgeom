---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 7"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# Reader::curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::curve` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:139](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:139)

```cpp
std::uint32_t Reader::curve(Inst edge) {
  const Inst c = follow(edge, a_.edge_geometry, kNoCurve);
  if (c == kNoInst) return placeholder_curve(brep::CurveKind::Unsupported, kNoInst);
  return curve_at(c, "edge #" + std::to_string(id(edge)));
}
```
<!-- context:end -->

## Connections
- [[dot-curve_at()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-placeholder_curve()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_105]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7