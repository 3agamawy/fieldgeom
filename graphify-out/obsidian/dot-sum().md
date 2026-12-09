---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 265"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
---

# .sum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:131](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:131)

```cpp
  double sum() {
    double v = product();
    for (;;) {
      if (take('+')) {
        v += product();
      } else if (take('-')) {
        v -= product();
      } else {
        return v;
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-product()]] - `calls` [EXTRACTED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[Formula_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265