---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:126)

```cpp
fg::io::ImportResult import(const std::string& name) {
  return fg::step::read(read_file(name), name, fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()]] - `calls` [EXTRACTED]
- [[TEST_P()_1]] - `calls` [EXTRACTED]
- [[read_file()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests