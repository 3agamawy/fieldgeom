---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L193"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# note()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:193](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:193)

```cpp
// Keeps the worst finding, and of two equally bad ones the first.
void note(Status& s, State state, std::string what, std::string where, std::string remedy) {
  if (rank(state) <= rank(s.state)) {
    return;
  }
  s.state = state;
  s.what = std::move(what);
  s.where = std::move(where);
  s.remedy = std::move(remedy);
}
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[State_3]] - `references` [EXTRACTED]
- [[Status_5]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[rank()]] - `calls` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds