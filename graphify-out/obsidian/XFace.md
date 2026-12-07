---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 125"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_125
---

# XFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:60)

```cpp
struct XFace {
  std::uint64_t id, surface;
  bool same;
  std::vector<XLoop> loops;
};
```
<!-- context:end -->

## Connections
- [[XLoop]] - `references` [EXTRACTED]
- [[XPart]] - `references` [EXTRACTED]
- [[id_3]] - `defines` [EXTRACTED]
- [[loops]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same]] - `defines` [EXTRACTED]
- [[surface_5]] - `defines` [EXTRACTED]
- [[uint64_t_10]] - `references` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_125