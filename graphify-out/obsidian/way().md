---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# way()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:65)

```cpp
std::string way(Vec3 d) { return "(" + fine(d.x) + ", " + fine(d.y) + ", " + fine(d.z) + ")"; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edge_text()]] - `calls` [EXTRACTED]
- [[fine()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[string_63]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]
- [[swept_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243