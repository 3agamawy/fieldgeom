---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 405"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_405
---

# text_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:45)

```cpp
std::string text_of(double v) {
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[fgchecks.cpp]] - `contains` [EXTRACTED]
- [[mesh()]] - `calls` [EXTRACTED]
- [[point_text()]] - `calls` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_405