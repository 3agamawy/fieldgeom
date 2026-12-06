---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 179"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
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
- [[code_3]] - `defines` [EXTRACTED]
- [[id_6]] - `defines` [EXTRACTED]
- [[line_4]] - `defines` [EXTRACTED]
- [[n]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_12]] - `references` [EXTRACTED]
- [[uint64_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179