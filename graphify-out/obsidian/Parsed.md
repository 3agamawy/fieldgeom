---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# Parsed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:25)

```cpp
struct Parsed {
  ExchangeFile file;
  fg::Diagnostics diags;
};
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[diags_1]] - `defines` [EXTRACTED]
- [[file_2]] - `defines` [EXTRACTED]
- [[parse()]] - `references` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers