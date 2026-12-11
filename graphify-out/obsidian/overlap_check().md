---
source_file: "apps/fg/model.cpp"
type: "code"
community: "Community 150"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# overlap_check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgmodel.cpp]] · [apps/fg/model.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.cpp:83)

```cpp
bool overlap_check(const std::string& text, brep::OverlapCheck& out) {
  if (text == "all") {
    out = brep::OverlapCheck::All;
  } else if (text == "freeform") {
    out = brep::OverlapCheck::Freeform;
  } else {
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[OverlapCheck]] - `references` [EXTRACTED]
- [[fgmodel.cpp]] - `contains` [EXTRACTED]
- [[probe()_1]] - `calls` [INFERRED]
- [[string_24]] - `references` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_150