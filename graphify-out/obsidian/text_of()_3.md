---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# text_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:22)

```cpp
std::string text_of(double v) {
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53