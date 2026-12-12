---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 28"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .off_axis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:31)

```cpp
  double off_axis(const Vec3& p) const {
    const Vec3 d = p - o;
    return norm(d - dot(d, z) * z);
  }
```
<!-- context:end -->

## Connections
- [[Round]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28