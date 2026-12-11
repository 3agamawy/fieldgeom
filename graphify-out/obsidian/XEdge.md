---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 338"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_338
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
- [[curve_16]] - `defines` [EXTRACTED]
- [[id_12]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same_1]] - `defines` [EXTRACTED]
- [[t0_6]] - `defines` [EXTRACTED]
- [[t1_5]] - `defines` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[v0_6]] - `defines` [EXTRACTED]
- [[v1_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_338