---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Byte Sources"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Byte_Sources
---

# joined()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:81)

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
- [[string_40]] - `references` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Byte_Sources