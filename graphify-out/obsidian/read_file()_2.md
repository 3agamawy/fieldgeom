---
source_file: "tests/cli_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:34)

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
- [[TEST()_5]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[path_4]] - `references` [EXTRACTED]
- [[string_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types