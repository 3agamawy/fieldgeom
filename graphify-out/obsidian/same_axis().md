---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 28"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# same_axis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:55)

```cpp
bool same_axis(const Round& a, const Round& b, double tol) {
  return norm(cross(a.z, b.z)) <= 1e-7 && a.off_axis(b.o) <= tol;
}
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[Round]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[same_round()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28