---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L710"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# many_instances()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:710](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:710)

```cpp
std::string many_instances(int count) {
  std::string data;
  data.reserve(static_cast<std::size_t>(count) * 48);
  for (int i = 1; i <= count; ++i) {
    data += "#" + std::to_string(i) + "=CARTESIAN_POINT('',(" + std::to_string(i) +
            ".5,-2.25E-1,#" + std::to_string(count - i + 1) + "));\n";
  }
  return data;
}
```
<!-- context:end -->

## Connections
- [[TEST()_4]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers