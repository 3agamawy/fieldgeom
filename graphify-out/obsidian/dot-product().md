---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 265"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
---

# .product()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:143](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:143)

```cpp
  double product() {
    if (take('-')) return -product();
    double v = power();
    for (;;) {
      if (take('*')) {
        v *= power();
      } else if (take('/')) {
        v /= power();
      } else {
        return v;
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-power()]] - `calls` [EXTRACTED]
- [[dot-product()]] - `calls` [EXTRACTED]
- [[dot-sum()]] - `calls` [EXTRACTED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[Formula_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265