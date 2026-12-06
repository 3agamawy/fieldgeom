---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 121"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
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
- [[TEST()_1]] - `calls` [EXTRACTED]
- [[TEST_P()_1]] - `calls` [EXTRACTED]
- [[read_file()_2]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121