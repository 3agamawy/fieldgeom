---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 128"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_128
---

# import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:146)

```cpp
fg::io::ImportResult import(const std::string& name) {
  return fg::step::read(read_file(name), name, fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[TEST_P()_2]] - `calls` [EXTRACTED]
- [[read_file()_1]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_128