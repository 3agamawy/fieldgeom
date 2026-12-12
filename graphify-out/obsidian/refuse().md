---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# refuse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:123](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:123)

```cpp
EditPlan refuse(std::string why) {
  EditPlan p;
  p.why = std::move(why);
  return p;
}
```
<!-- context:end -->

## Connections
- [[EditPlan]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[plan_edit()]] - `calls` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172