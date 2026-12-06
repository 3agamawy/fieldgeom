---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::placeholder_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placeholder_surface` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:127)

```cpp
std::uint32_t Reader::placeholder_surface(brep::SurfaceKind kind, Inst source) {
  brep::Surface s;
  s.kind = kind;
  if (source != kNoInst) s.source = src(source);
  part_->model.surfaces.push_back(s);
  return static_cast<std::uint32_t>(part_->model.surfaces.size() - 1);
}
```
<!-- context:end -->

## Connections
- [[dot-src()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan