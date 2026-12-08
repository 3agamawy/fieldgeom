---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 175"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:49)

```cpp
std::string place(Vec3 p) { return "(" + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z) + ")"; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edge_text()]] - `calls` [EXTRACTED]
- [[equation_text()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[mm()]] - `calls` [EXTRACTED]
- [[string_31]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175