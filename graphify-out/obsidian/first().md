---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Community 168"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_168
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
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_view_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_168