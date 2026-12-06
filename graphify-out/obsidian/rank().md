---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# rank()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:174)

```cpp
int rank(State s) {
  switch (s) {
    case State::Ok:
      return 0;
    case State::NotChecked:
      return 1;
    case State::Changed:
      return 2;
    case State::Broken:
      return 3;
    case State::Waiting:
      return 4;
    case State::Missing:
      return 5;
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[State_3]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[note()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds