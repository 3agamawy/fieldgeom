---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Diagnostics"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Diagnostics
---

# XDiag

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:95)

```cpp
struct XDiag {
  const char* code;
  std::uint64_t id;    // 0: any instance
  std::uint32_t line;  // 0: any line
  std::uint32_t n;
};
```
<!-- context:end -->

## Connections
- [[XFile]] - `references` [EXTRACTED]
- [[code]] - `defines` [EXTRACTED]
- [[id_2]] - `defines` [EXTRACTED]
- [[line]] - `defines` [EXTRACTED]
- [[n]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Diagnostics