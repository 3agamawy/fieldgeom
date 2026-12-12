---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:27)

```cpp
Vec3 unit(const Vec3& v) {
  const double l = norm(v);
  return l > 0.0 ? v / l : v;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[frame_along()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[pieces()]] - `calls` [EXTRACTED]
- [[plan_edit()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172