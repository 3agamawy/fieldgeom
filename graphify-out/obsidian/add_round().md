---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 74"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# add_round()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:144)

```cpp
void add_round(CurveKind kind, const Frame3& f, double a, double b, const Box3& where,
               std::vector<Curve>& out) {
  Curve k;
  k.kind = kind;
  k.f = f;
  k.a = a;
  k.b = b;
  if (holds(grown(where, std::max(a, b) + 0.01), f.origin)) out.push_back(k);
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Curve_19]] - `references` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]
- [[grown()_2]] - `calls` [EXTRACTED]
- [[holds()_1]] - `calls` [EXTRACTED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]
- [[plane_cylinder()]] - `calls` [EXTRACTED]
- [[vector_114]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74