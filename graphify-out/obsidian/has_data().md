---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L381"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# has_data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:381](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:381)

```cpp
bool has_data(const Model& m, const Curve& c) {
  return is_conic(c.kind) || (c.kind == CurveKind::BSpline && c.spline < m.splines.size());
}
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-middle_of()]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[Curve_17]] - `references` [EXTRACTED]
- [[Model_27]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[edge_text()]] - `calls` [INFERRED]
- [[is_conic()]] - `calls` [INFERRED]
- [[pointers_of()]] - `calls` [EXTRACTED]
- [[swept_text()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41