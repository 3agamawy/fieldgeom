---
source_file: "tests/reader_fuzz_test.cpp"
type: "code"
community: "Fuzz Test"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fuzz_Test
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_fuzz_test.cpp]] · [tests/reader_fuzz_test.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_fuzz_test.cpp:28)

```cpp
std::string read_file(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
  std::ostringstream s;
  s << in.rdbuf();
  return s.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `contains` [EXTRACTED]
- [[string_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fuzz_Test