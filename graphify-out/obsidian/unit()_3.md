---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L484"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:484](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:484)

```cpp
Vec3 unit(const Vec3& v) { return v / norm(v); }
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [INFERRED]
- [[dot-leaving()]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[dot-take_apart()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[frame_about()]] - `calls` [EXTRACTED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[normal()]] - `calls` [EXTRACTED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]
- [[plane_cylinder()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20