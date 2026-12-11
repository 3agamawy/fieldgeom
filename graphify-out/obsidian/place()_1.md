---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:64](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:64)

```cpp
std::string place(Vec3 p) { return "(" + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z) + ")"; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edge_text()]] - `calls` [EXTRACTED]
- [[equation_text()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[string_66]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]
- [[swept_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243