---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# point_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:114)

```cpp
std::string point_text(const Vec3& p) {
  return "(" + text_of(p.x) + ", " + text_of(p.y) + ", " + text_of(p.z) + ")";
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[text_of()_5]] - `calls` [EXTRACTED]
- [[write_round()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53