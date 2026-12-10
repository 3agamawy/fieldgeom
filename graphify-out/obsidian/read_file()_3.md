---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 234"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:36)

```cpp
std::string read_file(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  std::ostringstream all;
  all << in.rdbuf();
  return all.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[path_6]] - `references` [EXTRACTED]
- [[string_54]] - `references` [EXTRACTED]
- [[without_a_box()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234