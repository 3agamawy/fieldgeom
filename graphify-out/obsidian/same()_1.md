---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 305"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_305
---

# same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:59)

```cpp
// Takes as long for a key that is almost right as for one that is not.
bool same(std::string_view a, std::string_view b) {
  int off = a.size() == b.size() ? 0 : 1;
  for (std::size_t i = 0; i < a.size() && i < b.size(); ++i) off |= a[i] ^ b[i];
  return off == 0;
}
```
<!-- context:end -->

## Connections
- [[dot-guard()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_view_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_305