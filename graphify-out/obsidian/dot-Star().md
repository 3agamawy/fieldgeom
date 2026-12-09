---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 115"
location: "L1075"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_115
---

# .Star()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1075](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1075)

```cpp
  Star() {
    for (int i = 0; i < kSides; ++i) {
      const double a = 2.0 * 3.141592653589793 * i / kSides;
      const double r = (i % 2 == 0 ? 50.0 : 47.0) + 4.0 * std::sin(5.0 * a);
      corner.push_back({r * std::cos(a) + 3.0, r * std::sin(a) - 2.0, 0.0});
    }
    hole.push_back({3.0, -2.0, 9.0});
    for (int i = 0; i < 6; ++i) {
      const double a = 2.0 * 3.141592653589793 * (i + 0.2) / 6;
      hole.push_back({3.0 + 27.0 * std::cos(a), -2.0 + 27.0 * std::sin(a), 4.0 + 0.5 * i});
    }
  }
```
<!-- context:end -->

## Connections
- [[Star]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_115