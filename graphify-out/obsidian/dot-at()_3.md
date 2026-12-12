---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 312"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_312
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:115)

```cpp
  double at(Vec3 p) {
    p_ = p;
    i_ = 0;
    const double v = sum();
    EXPECT_EQ(i_, text_.size()) << text_.substr(i_, 40);
    return v;
  }
```
<!-- context:end -->

## Connections
- [[Formula_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_312