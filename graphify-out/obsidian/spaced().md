---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# spaced()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:80)

```cpp
std::string spaced(std::string_view name) {
  std::string out(name);
  std::replace(out.begin(), out.end(), '_', ' ');
  return out;
}
```
<!-- context:end -->

## Connections
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[string_view_34]] - `references` [EXTRACTED]
- [[write_text()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53