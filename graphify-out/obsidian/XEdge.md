---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 165"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_165
---

# XEdge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:47)

```cpp
struct XEdge {
  std::uint64_t id, curve, v0, v1;
  double t0, t1;
  bool same;
};
```
<!-- context:end -->

## Connections
- [[XPart]] - `references` [EXTRACTED]
- [[curve_5]] - `defines` [EXTRACTED]
- [[id_7]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same_1]] - `defines` [EXTRACTED]
- [[t0_3]] - `defines` [EXTRACTED]
- [[t1_3]] - `defines` [EXTRACTED]
- [[uint64_t_5]] - `references` [EXTRACTED]
- [[v0_2]] - `defines` [EXTRACTED]
- [[v1_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_165