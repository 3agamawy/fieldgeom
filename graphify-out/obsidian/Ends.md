---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:92](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:92)

```cpp
// The two ends as candidates: what is common to arcs of circles and of ellipses.
struct Ends {
  IVec3 p0, p1;
  Interval e0, e1;
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[e0]] - `defines` [EXTRACTED]
- [[e1]] - `defines` [EXTRACTED]
- [[ends_of()]] - `references` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[offer_ends()]] - `references` [EXTRACTED]
- [[p0]] - `defines` [EXTRACTED]
- [[p1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity