---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:36)

```cpp
bool finite(const Vec3& p) {
  return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[read_binary()]] - `calls` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104