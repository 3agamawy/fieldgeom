---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 144"
location: "L405"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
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
- [[dot-Box()_1]] - `calls` [EXTRACTED]
- [[dot-Ring()]] - `calls` [EXTRACTED]
- [[TEST()_31]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144