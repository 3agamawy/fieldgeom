---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# what_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:121](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:121)

```cpp
std::string what_of(const RoundFeature& f) { return std::string(f.material ? "boss" : "hole"); }
```
<!-- context:end -->

## Connections
- [[RoundFeature]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[plan_edit()]] - `calls` [EXTRACTED]
- [[status()]] - `calls` [EXTRACTED]
- [[string_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172