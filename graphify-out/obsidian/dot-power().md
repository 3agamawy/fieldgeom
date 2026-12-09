---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 265"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
---

# .power()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:156)

```cpp
  double power() {
    const double v = atom();
    return take('^') ? std::pow(v, atom()) : v;
  }
```
<!-- context:end -->

## Connections
- [[dot-atom()]] - `calls` [EXTRACTED]
- [[dot-product()]] - `calls` [EXTRACTED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[Formula_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265