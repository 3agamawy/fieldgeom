---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Diagnostic Record"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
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
- [[id_11]] - `defines` [EXTRACTED]
- [[loops_2]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[same_1]] - `defines` [EXTRACTED]
- [[surface_9]] - `defines` [EXTRACTED]
- [[uint64_t_29]] - `references` [EXTRACTED]
- [[vector_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record