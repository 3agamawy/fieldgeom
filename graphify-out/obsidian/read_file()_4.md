---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L516"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:516](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:516)

```cpp
std::string read_file(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  std::ostringstream text;
  text << in.rdbuf();
  return text.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173