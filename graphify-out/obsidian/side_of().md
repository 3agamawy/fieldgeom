---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 123"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# side_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:84)

```cpp
const char* side_of(const eval::Sample& s) {
  if (s.value > s.error_bound) return "outside";
  if (s.value < -s.error_bound) return "inside";
  return std::isfinite(s.error_bound) ? "on the surface, within the bound" : "not known";
}
```
<!-- context:end -->

## Connections
- [[Sample_4]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[write_json()]] - `calls` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123