---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 28"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:35)

```cpp
Vec3 unit(const Vec3& v) {
  const double length = norm(v);
  return length > 0.0 && std::isfinite(length) ? v / length : Vec3{0.0, 0.0, 1.0};
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[dfm()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28