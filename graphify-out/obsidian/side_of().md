---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 76"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_76
---

# side_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:86)

```cpp
const char* side_of(const eval::Sample& s) {
  if (s.value > s.error_bound) return "outside";
  if (s.value < -s.error_bound) return "inside";
  return std::isfinite(s.error_bound) ? "on the surface, within the bound" : "not known";
}
```
<!-- context:end -->

## Connections
- [[Sample_10]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_76