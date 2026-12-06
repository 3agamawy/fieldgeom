---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Geometry Reader"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Reader::placeholder_curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placeholder_curve` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:115)

```cpp
std::uint32_t Reader::placeholder_curve(brep::CurveKind kind, Inst source) {
  brep::Curve c;
  c.kind = kind;
  if (source != kNoInst) c.source = src(source);
  part_->model.curves.push_back(c);
  return static_cast<std::uint32_t>(part_->model.curves.size() - 1);
}
```
<!-- context:end -->

## Connections
- [[dot-src()]] - `calls` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader