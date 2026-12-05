---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Generated-File Test Cases"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Generated-File_Test_Cases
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
- [[diags_1]] - `defines` [EXTRACTED]
- [[exact_codes]] - `defines` [EXTRACTED]
- [[expect_assembly()]] - `references` [EXTRACTED]
- [[expect_diagnostics()]] - `references` [EXTRACTED]
- [[expected_files()]] - `references` [EXTRACTED]
- [[group_2]] - `defines` [EXTRACTED]
- [[instances_2]] - `defines` [EXTRACTED]
- [[name_13]] - `defines` [EXTRACTED]
- [[occurrences]] - `defines` [EXTRACTED]
- [[parts_1]] - `defines` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]
- [[vector_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Generated-File_Test_Cases