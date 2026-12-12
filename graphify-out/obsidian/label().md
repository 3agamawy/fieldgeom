---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:37)

```cpp
// A label in front of a line of a feature, as wide as the widest of the fixed ones.
std::string label(std::string_view text) {
  std::string out = "      " + std::string(text);
  out.resize(std::max<std::size_t>(out.size() + 1, 15), ' ');
  return out;
}
```
<!-- context:end -->

## Connections
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_127]] - `references` [EXTRACTED]
- [[string_view_35]] - `references` [EXTRACTED]
- [[write_round()]] - `calls` [EXTRACTED]
- [[write_text()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53