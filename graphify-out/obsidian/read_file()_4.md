---
source_file: "tests/report_test.cpp"
type: "code"
community: "Expected Part Data"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:30)

```cpp
bool read_file(const fs::path& path, std::string& out) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return false;
  std::ostringstream all;
  all << in.rdbuf();
  out = all.str();
  return true;
}
```
<!-- context:end -->

## Connections
- [[TEST_P()]] - `calls` [EXTRACTED]
- [[path_7]] - `references` [EXTRACTED]
- [[read_model()]] - `calls` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data