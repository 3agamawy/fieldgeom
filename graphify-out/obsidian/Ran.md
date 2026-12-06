---
source_file: "tests/cli_test.cpp"
type: "code"
community: "CLI Tests"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/CLI_Tests
---

# Ran

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:54)

```cpp
// What one command did. (Not "Run": a test body sees testing::Test::Run under that name.)
struct Ran {
  int code = 0;
  std::string out, err;
};
```
<!-- context:end -->

## Connections
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[code_1]] - `defines` [EXTRACTED]
- [[err]] - `defines` [EXTRACTED]
- [[out_1]] - `defines` [EXTRACTED]
- [[run()_1]] - `references` [EXTRACTED]
- [[string_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/CLI_Tests