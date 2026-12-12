---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# parallel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:31)

```cpp
bool parallel(const Vec3& a, const Vec3& b) { return norm(cross(a, b)) < kSame; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[outline()_1]] - `calls` [EXTRACTED]
- [[same()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20