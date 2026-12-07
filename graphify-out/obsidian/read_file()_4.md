---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Expected Part Data"
location: "L405"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:405](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:405)

```cpp
std::string read_file(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
  EXPECT_TRUE(in.good()) << name;
  std::ostringstream text;
  text << in.rdbuf();
  return text.str();
}
```
<!-- context:end -->

## Connections
- [[dot-Box()]] - `calls` [EXTRACTED]
- [[dot-Ring()]] - `calls` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data