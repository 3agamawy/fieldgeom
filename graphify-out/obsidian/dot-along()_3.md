---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 28"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:30)

```cpp
  double along(const Vec3& p) const { return dot(p - o, z); }
```
<!-- context:end -->

## Connections
- [[Round]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28