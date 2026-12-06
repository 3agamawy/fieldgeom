---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L225"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# stored()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:225](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:225)

```cpp
std::string stored(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/shape/" + name, std::ios::binary);
  std::stringstream text;
  text << in.rdbuf();
  return text.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission