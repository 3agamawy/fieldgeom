---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# refuse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:149](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:149)

```cpp
Curvature refuse(Curvature out, std::string why) {
  out.found = false;
  out.by = CurvatureBy::None;
  out.why = std::move(why);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Curvature_4]] - `references` [EXTRACTED]
- [[curvature()_2]] - `calls` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[string_129]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56