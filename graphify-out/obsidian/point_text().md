---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# point_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:51)

```cpp
std::string point_text(const Vec3& p) {
  return "(" + text_of(p.x) + ", " + text_of(p.y) + ", " + text_of(p.z) + ")";
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]
- [[text_of()_4]] - `calls` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405