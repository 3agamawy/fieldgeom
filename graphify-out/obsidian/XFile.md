---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 197"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# XFile

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:101)

```cpp
struct XFile {
  const char* name;
  const char* group;
  bool exact_codes;
  std::uint64_t instances;  // 0: the text itself is damaged, so the count is not fixed
  std::vector<XPart> parts;
  std::vector<XOcc> occurrences;
  std::vector<XDiag> diags;
};
```
<!-- context:end -->

## Connections
- [[XDiag]] - `references` [EXTRACTED]
- [[XOcc]] - `references` [EXTRACTED]
- [[XPart]] - `references` [EXTRACTED]
- [[add_file()]] - `references` [EXTRACTED]
- [[all_files()]] - `references` [EXTRACTED]
- [[diags]] - `defines` [EXTRACTED]
- [[exact_codes]] - `defines` [EXTRACTED]
- [[expect_assembly()]] - `references` [EXTRACTED]
- [[expect_diagnostics()]] - `references` [EXTRACTED]
- [[expected_files()]] - `references` [EXTRACTED]
- [[group_4]] - `defines` [EXTRACTED]
- [[instances]] - `defines` [EXTRACTED]
- [[name_18]] - `defines` [EXTRACTED]
- [[occurrences_1]] - `defines` [EXTRACTED]
- [[parts_2]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_197