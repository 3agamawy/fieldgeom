---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 178"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# Zero

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:119)

```cpp
// A place where a polynomial may be zero, in the parameter it was given in.
struct Zero {
  double lo = 0.0;
  double hi = 1.0;
  // Exactly one root lies strictly between lo and hi, and the polynomial changes sign there.
  // Otherwise the place may hold any number of roots, or none.
  bool simple = false;
  double bound = kInf;  // between lo and hi the polynomial is nowhere larger than this in size
};
```
<!-- context:end -->

## Connections
- [[dot-Isolator()]] - `references` [EXTRACTED]
- [[Isolator]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[bound_1]] - `defines` [EXTRACTED]
- [[hi_4]] - `defines` [EXTRACTED]
- [[isolate()]] - `references` [EXTRACTED]
- [[lo_4]] - `defines` [EXTRACTED]
- [[simple_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178