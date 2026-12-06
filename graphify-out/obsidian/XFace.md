---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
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
- [[id_10]] - `defines` [EXTRACTED]
- [[loops_2]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same_1]] - `defines` [EXTRACTED]
- [[surface_6]] - `defines` [EXTRACTED]
- [[uint64_t_22]] - `references` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops