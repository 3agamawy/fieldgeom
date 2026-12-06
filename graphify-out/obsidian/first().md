---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# first()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:59)

```cpp
const fg::Diagnostic* first(const fg::Diagnostics& d, std::string_view code) {
  for (const auto& item : d.items()) {
    if (item.code == code) return &item;
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[TEST()_8]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_view_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers