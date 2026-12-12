---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# joined()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:85)

```cpp
std::string joined(std::string_view name) {
  std::string out(name);
  std::replace(out.begin(), out.end(), ' ', '_');
  return out;
}
```
<!-- context:end -->

## Connections
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_127]] - `references` [EXTRACTED]
- [[string_view_35]] - `references` [EXTRACTED]
- [[write_json()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53