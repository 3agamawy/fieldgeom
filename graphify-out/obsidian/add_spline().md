---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L496"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# add_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:496](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:496)

```cpp
const char* add_spline(const BSplineCurve& c, double t0, double t1, PieceCurve& out) {
  if (const char* why = refuse(c)) {
    return why;
  }
  if (!std::isfinite(t0) || !std::isfinite(t1)) {
    return "has no length on its curve";
  }
  const Undo undo(out);
  if (const char* why = append(c, t0, t1, out)) {
    return undo(why);
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-undo()]] - `calls` [INFERRED]
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[append()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[refuse()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6