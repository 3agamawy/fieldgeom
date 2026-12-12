---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# percent()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:55)

```cpp
std::string percent(double share) {
  char buffer[32];
  std::snprintf(buffer, sizeof buffer, "%.1f%%", 100.0 * share);
  return buffer;
}
```
<!-- context:end -->

## Connections
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[string_111]] - `references` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405