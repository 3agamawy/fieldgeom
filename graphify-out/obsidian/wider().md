---
source_file: "tests/data/layering/rounding/src/brep/planted.cpp"
type: "code"
community: "Community 225"
location: "L6"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# wider()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepplanted.cpp]] · [tests/data/layering/rounding/src/brep/planted.cpp:6](vscode://file/C:/Users/3agamawy/fieldgeom/tests/data/layering/rounding/src/brep/planted.cpp:6)

```cpp
double wider(double x) { return std::nextafter(x, 1e300); }
```
<!-- context:end -->

## Connections
- [[brepplanted.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225