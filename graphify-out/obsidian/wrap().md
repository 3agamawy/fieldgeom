---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Community 127"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_127
---

# wrap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:42)

```cpp
std::string wrap(std::string_view data) { return std::string(kHead) + std::string(data) + kTail; }
```
<!-- context:end -->

## Connections
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[string_view_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_127