---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Edge Tessellation"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:33)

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
- [[string_34]] - `references` [EXTRACTED]
- [[string_view_20]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation