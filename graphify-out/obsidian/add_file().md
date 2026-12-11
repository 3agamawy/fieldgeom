---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 197"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# add_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:118)

```cpp
bool add_file(XFile file) {
  all_files().push_back(std::move(file));
  return true;
}
```
<!-- context:end -->

## Connections
- [[XFile]] - `references` [EXTRACTED]
- [[all_files()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_197