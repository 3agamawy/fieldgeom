---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 274"
location: "L272"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_274
---

# has_data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:272](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:272)

```cpp
bool has_data(const Model& m, const Curve& c) {
  return is_conic(c.kind) || (c.kind == CurveKind::BSpline && c.spline < m.splines.size());
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[Curve_12]] - `references` [EXTRACTED]
- [[Model_14]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[edge_text()]] - `calls` [INFERRED]
- [[is_conic()]] - `calls` [INFERRED]
- [[pointers_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_274